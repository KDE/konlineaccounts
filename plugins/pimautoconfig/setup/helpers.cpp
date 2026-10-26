/*
 *   SPDX-FileCopyrightText: 2026 Kenny Lorin <kenny.lorin@enioka.com>
 *
 *   SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "setup_debug.h"

#include "helpers.h"

#include <klocalizedstring.h>
#include <qmetaobject.h>

QString Helpers::toUserString(const KAccountAutoconfigServer::AuthenticationType &authentication)
{
    switch (authentication) {
    case KAccountAutoconfigServer::UnknownAuthentication:
        return i18n("Unknown");
    case KAccountAutoconfigServer::Basic:
        return i18n("Basic");
    case KAccountAutoconfigServer::Digest:
        return i18n("Digest");
    case KAccountAutoconfigServer::OAuth2:
        return i18n("OAuth2");
    case KAccountAutoconfigServer::PasswordCleartext:
        return i18n("Cleartext password");
    case KAccountAutoconfigServer::PasswordEncrypted:
        return i18n("Encrypted password");
    case KAccountAutoconfigServer::NTLM:
        return i18n("NTLM");
    case KAccountAutoconfigServer::GSSAPI:
        return i18n("GSSAPI");
    case KAccountAutoconfigServer::TlsClientCert:
        return i18n("TLS client certificate");
    case KAccountAutoconfigServer::ClientIpAddress:
        return i18n("Client IP address");
    default:
        qCWarning(LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP) << "Unsupported authentication type" << authentication;
        return QString::fromUtf8(QMetaEnum::fromType<KAccountAutoconfigServer::AuthenticationType>().valueToKey(authentication));
    }
}

QString Helpers::protocolToString(KAccountAutoconfigServer::Protocol protocol)
{
    return QString::fromUtf8(QMetaEnum::fromType<KAccountAutoconfigServer::Protocol>().valueToKey(protocol));
}

QString Helpers::socketTypeToString(KAccountAutoconfigServer::SocketType socket)
{
    return QString::fromUtf8(QMetaEnum::fromType<KAccountAutoconfigServer::SocketType>().valueToKey(socket));
}

QString Helpers::authenticationTypeToString(KAccountAutoconfigServer::AuthenticationType authentication)
{
    return QString::fromUtf8(QMetaEnum::fromType<KAccountAutoconfigServer::AuthenticationType>().valueToKey(authentication));
}
