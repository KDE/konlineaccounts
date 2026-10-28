/*
 *   SPDX-FileCopyrightText: 2026 Kenny Lorin <kenny.lorin@enioka.com>
 *
 *   SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <KCompositeJob>

#include "loginresult.h"
#include "logintestjobbase.h"

class LoginTestJob : public KCompositeJob
{
    Q_OBJECT

public:
    explicit LoginTestJob(QObject *parent = nullptr);

    void start() override;

    void setEmail(const QString &email);
    void setPassword(const QString &password);

    void addServer(const KAccountAutoconfigServer &server);

    QList<LoginResult> result;

protected:
    Q_SLOT void slotResult(KJob *job) override;

private:
    QString m_email;
    QString m_password;

    LoginTestJobBase *createImapLoginTestJob(const KAccountAutoconfigServer &server);
    LoginTestJobBase *createSmtpLoginTestJob(const KAccountAutoconfigServer &server);
};
