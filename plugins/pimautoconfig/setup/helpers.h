/*
 *   SPDX-FileCopyrightText: 2026 Kenny Lorin <kenny.lorin@enioka.com>
 *
 *   SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <KAccountAutoconfigServer>

#include <QString>

class Helpers
{
public:
    static QString toUserString(const KAccountAutoconfigServer::AuthenticationType &authentication);
    static QString protocolToString(KAccountAutoconfigServer::Protocol protocol);
    static QString socketTypeToString(KAccountAutoconfigServer::SocketType socket);
    static QString authenticationTypeToString(KAccountAutoconfigServer::AuthenticationType authentication);
};
