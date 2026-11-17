/*
 *   SPDX-FileCopyrightText: 2026 Kenny Lorin <kenny.lorin@enioka.com>
 *
 *   SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <QAbstractListModel>

#include "loginresult.h"

class LoginResultListModel : public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(int successCount READ successCount NOTIFY successCountChanged)

public:
    explicit LoginResultListModel(QObject *parent);

    enum LoginTestDisplayRoles {
        UrlRole = Qt::UserRole + 1,
        HostRole,
        PortRole,
        ProtocolRole,
        AuthenticationTypeRole,
        SocketTypeRole,
        LoginResultRole,
        LoginResultErrorStringRole,
    };

    [[nodiscard]] int rowCount(const QModelIndex &parent) const override;

    [[nodiscard]] QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

    void setLoginResult(const QList<LoginResult> &result);

    [[nodiscard]] QList<LoginResult> getItems() const;

    [[nodiscard]] int successCount() const;

Q_SIGNALS:
    void countChanged();
    void successCountChanged();

private:
    QList<LoginResult> m_items;
};
