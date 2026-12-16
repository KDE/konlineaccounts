/*
 *   SPDX-FileCopyrightText: 2026 Kenny Lorin <kenny.lorin@enioka.com>
 *
 *   SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "imaplogintestjob.h"

#include <KIMAP/CapabilitiesJob>
#include <KIMAP/Session>

#include "setup_debug.h"

#include <KLocalizedString>
#include <debug.h>
#include <kimap/loginjob.h>

namespace
{
QList<KIMAP::LoginJob::AuthenticationMode> getActualAuthenticationModesForRequest(KAccountAutoconfigServer::AuthenticationType requestedAuthenticationType)
{
    switch (requestedAuthenticationType) {
    case KAccountAutoconfigServer::PasswordCleartext:
        return {
            KIMAP::LoginJob::ClearText,
            KIMAP::LoginJob::Login,
            KIMAP::LoginJob::Plain,
        };
    case KAccountAutoconfigServer::PasswordEncrypted:
        return {
            KIMAP::LoginJob::CramMD5,
            KIMAP::LoginJob::DigestMD5,
        };
    case KAccountAutoconfigServer::NTLM:
        return {
            KIMAP::LoginJob::NTLM,
        };
    case KAccountAutoconfigServer::GSSAPI:
        return {
            KIMAP::LoginJob::GSSAPI,
        };
    case KAccountAutoconfigServer::OAuth2:
        return {
            KIMAP::LoginJob::XOAuth2,
        };
    case KAccountAutoconfigServer::Basic:
    case KAccountAutoconfigServer::Digest:
    case KAccountAutoconfigServer::TlsClientCert:
    case KAccountAutoconfigServer::ClientIpAddress:
        qCDebug(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP) << "Unsupported authentication type" << requestedAuthenticationType;
        return {};
    case KAccountAutoconfigServer::UnknownAuthentication:
        Q_UNREACHABLE();
    }
    return {};
}

QString getAuthenticationModeAsCapabilityString(KIMAP::LoginJob::AuthenticationMode authenticationMode)
{
    switch (authenticationMode) {
    case KIMAP::LoginJob::ClearText:
        return {};
    case KIMAP::LoginJob::Login:
        return QStringLiteral("AUTH=LOGIN");
    case KIMAP::LoginJob::Plain:
        return QStringLiteral("AUTH=PLAIN");
    case KIMAP::LoginJob::CramMD5:
        return QStringLiteral("AUTH=CRAM-MD5");
    case KIMAP::LoginJob::DigestMD5:
        return QStringLiteral("AUTH=DIGEST-MD5");
    case KIMAP::LoginJob::NTLM:
        return QStringLiteral("AUTH=NTLM");
    case KIMAP::LoginJob::GSSAPI:
        return QStringLiteral("AUTH=GSSAPI");
    case KIMAP::LoginJob::Anonymous:
        return QStringLiteral("AUTH=ANONYMOUS");
    case KIMAP::LoginJob::XOAuth2:
        return QStringLiteral("AUTH=XOAUTH2");
    }
    return {};
}
}

IMAPLoginTestJob::IMAPLoginTestJob(QObject *parent)
    : LoginTestJobBase(parent)
{
}

void IMAPLoginTestJob::setHostname(const QString &hostname)
{
    m_hostname = hostname;
}

void IMAPLoginTestJob::setPort(int port)
{
    m_port = port;
}

void IMAPLoginTestJob::setSocketType(KAccountAutoconfigServer::SocketType socket)
{
    Q_ASSERT(socket != KAccountAutoconfigServer::UnknownSocketType);
    switch (socket) {
    case KAccountAutoconfigServer::Plain:
        m_encryption = KIMAP::LoginJob::Unencrypted;
        break;
    case KAccountAutoconfigServer::SSL:
        m_encryption = KIMAP::LoginJob::SSLorTLS;
        break;
    case KAccountAutoconfigServer::STARTTLS:
        m_encryption = KIMAP::LoginJob::STARTTLS;
        break;
    default:
        qCWarning(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP) << "Socket type" << socket << "not handled";
        Q_UNREACHABLE();
    }
}

void IMAPLoginTestJob::setRequestedAuthenticationType(const KAccountAutoconfigServer::AuthenticationType &authentication)
{
    requestedAuthenticationType = authentication;
}

void IMAPLoginTestJob::login()
{
    qCDebug(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP) << "Will attempt the following authentication modes:"
                                                     << getActualAuthenticationModesForRequest(requestedAuthenticationType);

    m_currentAuthenticationModeIndex = 0;
    const auto session = new KIMAP::Session(m_hostname, m_port, this);
    const auto capabilitiesJob = new KIMAP::CapabilitiesJob(session);
    connect(capabilitiesJob, &KJob::result, this, [this, capabilitiesJob, session] {
        auto sessionForNextCalls = session;
        if (capabilitiesJob->error()) {
            qCWarning(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP)
                << "IMAP capabilities query failed:" << capabilitiesJob->errorString() << "Using default empty list";
            if (session->state() == KIMAP::Session::Disconnected) {
                sessionForNextCalls = new KIMAP::Session(m_hostname, m_port, this);
            }
        }

        qCDebug(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP) << "Got IMAP capabilities:" << capabilitiesJob->capabilities();
        tryNextAuthenticationMode(sessionForNextCalls, capabilitiesJob->capabilities());
    });
    capabilitiesJob->start();
}

void IMAPLoginTestJob::tryNextAuthenticationMode(KIMAP::Session *session, const QStringList &capabilities)
{
    const auto modes = getActualAuthenticationModesForRequest(requestedAuthenticationType);
    if (m_currentAuthenticationModeIndex >= modes.size()) {
        setError(NoValidAuthenticationMode);
        setErrorText(i18n("Authentication failed"));
        emitResult();
        return;
    }

    const auto authenticationMode = modes[m_currentAuthenticationModeIndex];

    const auto authModeCap = getAuthenticationModeAsCapabilityString(authenticationMode);
    if (!capabilities.empty() && !capabilities.contains(authModeCap)) {
        qCWarning(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP)
            << authModeCap << "(" << authenticationMode << ")" << "not part of capabilities listed by server, skipping";
        m_currentAuthenticationModeIndex++;
        tryNextAuthenticationMode(session, capabilities);
        return;
    }

    const auto login = new KIMAP::LoginJob(session);
    login->setUserName(m_username);
    login->setPassword(m_password);
    login->setEncryptionMode(m_encryption);
    qCDebug(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP) << "Attempting login with" << authenticationMode;
    login->setAuthenticationMode(authenticationMode);
    login->start();

    connect(login, &KJob::result, this, [this, login, session, capabilities] {
        if (login->error()) {
            qCWarning(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP) << "IMAP login failed" << login->errorString();
            if (session->state() == KIMAP::Session::Disconnected) {
                qCWarning(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP) << "Got disconnected, stopping here";
                setError(SessionDisconnected);
                setErrorText(i18n("Server closed connection"));
                emitResult();
                return;
            }

            m_currentAuthenticationModeIndex++;
            tryNextAuthenticationMode(session, capabilities);
            return;
        }

        qCInfo(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP) << "IMAP login succeeded";
        emitResult();
    });
}
