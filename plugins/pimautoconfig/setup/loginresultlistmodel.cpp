/*
 *   SPDX-FileCopyrightText: 2026 Kenny Lorin <kenny.lorin@enioka.com>
 *
 *   SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "loginresultlistmodel.h"

#include "helpers.h"

#include <algorithm>

LoginResultListModel::LoginResultListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int LoginResultListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_items.size();
}

QVariant LoginResultListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.parent().isValid() || index.column() != 0 || index.row() < 0 || index.row() >= m_items.size())
        return {};

    const auto loginResult = m_items.at(index.row());
    switch (role) {
    case Qt::DisplayRole:
        return QStringLiteral("Login %1 for server {url: %2, protocol: %3, authenticationType: %4, socketType: %5}")
            .arg(loginResult.loginSuccess ? "succeeded" : "failed")
            .arg(loginResult.server.url().toDisplayString())
            .arg(loginResult.server.protocol())
            .arg(loginResult.server.authenticationType())
            .arg(loginResult.server.socketType());
    case UrlRole:
        return loginResult.server.url();
    case HostRole:
        return loginResult.server.url().host();
    case PortRole:
        return loginResult.server.url().port();
    case ProtocolRole:
        return Helpers::protocolToString(loginResult.server.protocol());
    case AuthenticationTypeRole:
        return Helpers::toUserString(loginResult.server.authenticationType());
    case SocketTypeRole:
        return Helpers::socketTypeToString(loginResult.server.socketType());
    case LoginResultRole:
        return loginResult.loginSuccess;
    case LoginResultErrorStringRole:
        return loginResult.errorString;
    default:
        return {};
    }
}

QHash<int, QByteArray> LoginResultListModel::roleNames() const
{
    auto parentRoles = QAbstractListModel::roleNames();
    parentRoles.insert(QHash<int, QByteArray>{
        {UrlRole, "url"},
        {HostRole, "host"},
        {PortRole, "port"},
        {ProtocolRole, "protocol"},
        {AuthenticationTypeRole, "authenticationType"},
        {SocketTypeRole, "socketType"},
        {LoginResultRole, "loginResult"},
        {LoginResultErrorStringRole, "loginResultErrorString"},
    });
    return parentRoles;
}

void LoginResultListModel::setLoginResult(const QList<LoginResult> &result)
{
    auto sortedResult = result;
    std::ranges::sort(sortedResult, [](const auto &a, const auto &b) {
        return a.server.protocol() < b.server.protocol();
    });

    beginResetModel();
    m_items = sortedResult;
    endResetModel();
    Q_EMIT countChanged();
    Q_EMIT successCountChanged();
}

QList<LoginResult> LoginResultListModel::getItems() const
{
    return m_items;
}

int LoginResultListModel::successCount() const
{
    return std::ranges::count_if(m_items, [](const auto &item) {
        return item.loginSuccess;
    });
}
