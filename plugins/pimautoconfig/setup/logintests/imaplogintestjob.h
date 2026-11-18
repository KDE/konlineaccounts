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
    explicit IMAPLoginTestJob(const KAccountAutoconfigServer &server, QObject *parent = nullptr);

protected:
    void login() override;

private:
    int m_currentAuthenticationModeIndex = 0;
    void tryNextAuthenticationMode(KIMAP::Session *session, const QStringList &capabilities);
};
