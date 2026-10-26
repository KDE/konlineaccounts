/*
 *   SPDX-FileCopyrightText: 2026 Kenny Lorin <kenny.lorin@enioka.com>
 *
 *   SPDX-License-Identifier: GPL-2.0-or-later
 */

pragma ComponentBehavior: Bound

import QtQml
import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.ki18n
import org.kde.konlineaccounts.pimautoconfig
import org.kde.konlineaccounts

Kirigami.AbstractCard {
    Layout.fillWidth: true

    KI18nContext {
        id: _tr
        translationDomain: "konlineaccounts_pimautoconfig"
    }

    required property string host
    required property int port
    required property string protocol
    required property string authenticationType
    required property string socketType
    required property bool loginResult
    required property string loginResultErrorString

    header: RowLayout {
        Kirigami.Heading {
            Layout.fillWidth: true
            text: protocol
        }
    }

    contentItem: Kirigami.Padding
    {
        padding: Kirigami.Units.smallSpacing
        contentItem: ColumnLayout {
            RowLayout {
                Text {
                    Layout.fillWidth: true
                    text: _tr.i18n(`Host: <b>${host}</b>`)
                }
                Text {
                    text: _tr.i18n(`Port: <b>${port}</b>`)
                }
            }
            RowLayout {
                Text {
                    Layout.fillWidth: true
                    text: _tr.i18n(`Authentication: <b>${authenticationType}</b>`)
                }
                Text {
                    text: _tr.i18n(`Socket: <b>${socketType}</b>`)
                }
            }
            Kirigami.InlineMessage {
                Layout.fillWidth: true
                type: Kirigami.MessageType.Error
                visible: !loginResult
                text: visible ? _tr.i18n(loginResultErrorString) : ""
            }
        }
    }
}
