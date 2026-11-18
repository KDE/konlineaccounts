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
    // TODO: add other protocols
    default:
        qCInfo(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP) << "Unsupported protocol" << server.protocol();
        break;
    }
}
