# SPDX-FileCopyrightText: 2026 Kenny Lorin <kenny.lorin@enioka.com>
# SPDX-License-Identifier: BSD-2-Clause

set(KACCOUNTAUTOCONFIG_LIB_VERSION "1.0.0")
find_package(KF6AccountAutoconfig ${KACCOUTAUTOCONFIG_LIB_VERSION} CONFIG REQUIRED)

set(KIMAP_LIB_VERSION "6.8.40")
find_package(KPim6IMAP ${KIMAP_LIB_VERSION} CONFIG REQUIRED)

set(KSMTP_LIB_VERSION "6.8.40")
find_package(KPim6SMTP ${KSMTP_LIB_VERSION} CONFIG REQUIRED)

find_package(KF6 REQUIRED COMPONENTS Kirigami)

set(AUTOCONFIG_SETUP_SRCS
        helpers.cpp
        helpers.h
        pimautoconfigsetup.cpp
        loginresult.h
        serverlistmodel.cpp
        serverlistmodel.h
        loginresultlistmodel.cpp
        loginresultlistmodel.h
        kaccountautoconfigserverforeign.h
)

set(LOGIN_TESTS_SRCS
        logintests/logintestjob.cpp
        logintests/logintestjob.h
        logintests/logintestjobbase.cpp
        logintests/logintestjobbase.h
        logintests/imaplogintestjob.cpp
        logintests/imaplogintestjob.h
        logintests/smtplogintestjob.cpp
        logintests/smtplogintestjob.h
)

ecm_add_qml_module(pimautoconfigsetup
        URI "org.kde.konlineaccounts.pimautoconfig"
        QML_FILES Main.qml ProtocolServerSelect.qml LoginTestResultCard.qml
        GENERATE_PLUGIN_SOURCE
        DEPENDENCIES QtCore org.kde.konlineaccounts
)
target_sources(pimautoconfigsetup PRIVATE ${AUTOCONFIG_SETUP_SRCS} ${LOGIN_TESTS_SRCS})
target_link_libraries(pimautoconfigsetup
        PRIVATE
        KF6::I18n
        KF6::AccountAutoconfig
        KPim6::IMAP
        KPim6::SMTP
        Qt6Keychain::Qt6Keychain
        KF6::Kirigami
        accounts
)
ecm_finalize_qml_module(pimautoconfigsetup)

ecm_qt_declare_logging_category(pimautoconfigsetup
        HEADER setup_debug.h
        IDENTIFIER LOG_KONLINEACCOUNTS_PIMAUTOCONFIG_SETUP
        CATEGORY_NAME konlineaccounts.pimautoconfig.setup
        DESCRIPTION "KOnlineAccounts PIM Autoconfig Setup"
        EXPORT KOnlineAccounts
)
