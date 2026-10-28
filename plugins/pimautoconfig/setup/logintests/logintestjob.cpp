/*
 *   SPDX-FileCopyrightText: 2026 Kenny Lorin <kenny.lorin@enioka.com>
 *
 *   SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "logintestjob.h"

#include "setup_debug.h"
#include <KAccountAutoconfigServer>

#include <qloggingcategory.h>

#include "imaplogintestjob.h"
#include "logintestjobbase.h"
#include "smtplogintestjob.h"

LoginTestJob::LoginTestJob(QObject *parent)
    : KCompositeJob(parent)
{
}

void LoginTestJob::start()
{
    if (!hasSubjobs()) {
        emitResult();
        return;
    }

    for (const auto job : subjobs()) {
        job->start();
    }
}

void LoginTestJob::setEmail(const QString &email)
{
    m_email = email;
}

void LoginTestJob::setPassword(const QString &password)
{
    m_password = password;
}

void LoginTestJob::slotResult(KJob *job)
{
    KCompositeJob::slotResult(job);
    if (!hasSubjobs()) {
        emitResult();
    }
}

LoginTestJobBase *LoginTestJob::createImapLoginTestJob(const KAccountAutoconfigServer &server)
{
    auto const imap = new IMAPLoginTestJob(this);
    imap->setHostname(server.url().host());
    imap->setPort(server.url().port());
    imap->setUsername(m_email);
    imap->setPassword(m_password);
    imap->setSocketType(server.socketType());
    imap->setRequestedAuthenticationType(server.authenticationType());

    connect(imap, &KJob::finished, this, [this, imap, server] {
        result.emplace_back(LoginResult{
            .server = server,
            .loginSuccess = imap->error() == NoError,
            .errorString = imap->errorString(),
        });
    });

    return imap;
}

LoginTestJobBase *LoginTestJob::createSmtpLoginTestJob(const KAccountAutoconfigServer &server)
{
    const auto smtp = new SMTPLoginTestJob(this);
    smtp->setHostname(server.url().host());
    smtp->setPort(server.url().port());
    smtp->setUsername(m_email);
    smtp->setPassword(m_password);
    smtp->setSocketType(server.socketType());
    smtp->setAuthenticationType(server.authenticationType());

    connect(smtp, &KJob::finished, this, [this, smtp, server] {
        result.emplace_back(LoginResult{
            .server = server,
            .loginSuccess = smtp->error() == NoError,
            .errorString = smtp->errorString(),
        });
    });

    return smtp;
}

void LoginTestJob::addServer(const KAccountAutoconfigServer &server)
{
    if (server.socketType() == KAccountAutoconfigServer::UnknownSocketType) {
        qCInfo(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP) << "Will not attempt login for server with unknown socket type";
        return;
    }

    switch (server.protocol()) {
    case KAccountAutoconfigServer::IMAP:
        addSubjob(createImapLoginTestJob(server));
        break;
    case KAccountAutoconfigServer::SMTP:
        addSubjob(createSmtpLoginTestJob(server));
        break;
    // TODO: add other protocols
    default:
        qCInfo(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP) << "Unsupported protocol" << server.protocol();
        break;
    }
}
