/*
 *   SPDX-FileCopyrightText: 2026 Kenny Lorin <kenny.lorin@enioka.com>
 *
 *   SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once
#include "logintestjobbase.h"

#include <KAccountAutoconfigServer>

#include <KIMAP/LoginJob>

class IMAPLoginTestJob : public LoginTestJobBase
{
    Q_OBJECT

public:
    explicit IMAPLoginTestJob(QObject *parent = nullptr);

    void setHostname(const QString &hostname);
    void setPort(int port);
    void setSocketType(KAccountAutoconfigServer::SocketType socket);
    void setRequestedAuthenticationType(const KAccountAutoconfigServer::AuthenticationType &authentication);

protected:
    void login() override;

private:
    int m_currentAuthenticationModeIndex = 0;
    void tryNextAuthenticationMode(KIMAP::Session *session, const QStringList &capabilities);

    QString m_hostname;
    int m_port = 0;

    KAccountAutoconfigServer::AuthenticationType requestedAuthenticationType =
        KAccountAutoconfigServer::UnknownAuthentication; // should be overridden with a call to setAuthenticationMode
    KIMAP::LoginJob::AuthenticationMode m_authentication =
        KIMAP::LoginJob::AuthenticationMode::Anonymous; // should be overridden with a call to setAuthenticationMode

    KIMAP::LoginJob::EncryptionMode m_encryption = KIMAP::LoginJob::EncryptionMode::Unencrypted; // should be overridden with a call to setEncryptionMode
};
