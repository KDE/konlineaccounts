/*
 *   SPDX-FileCopyrightText: 2026 Kenny Lorin <kenny.lorin@enioka.com>
 *
 *   SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once
#include "kaccountautoconfigserver.h"

struct LoginResult {
    KAccountAutoconfigServer server;
    bool loginSuccess;
    QString errorString;
};

inline QDebug operator<<(QDebug debug, const LoginResult &result)
{
    QDebugStateSaver saver(debug);
    debug.nospace() << "LoginResult("
                    << "server=" << result.server << ", loginSuccess=" << result.loginSuccess << ", errorString=" << result.errorString << ')';
    return debug;
}
