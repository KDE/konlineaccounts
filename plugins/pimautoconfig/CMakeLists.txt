# SPDX-FileCopyrightText: 2026 Kenny Lorin <kenny.lorin@enioka.com>
# SPDX-License-Identifier: BSD-2-Clause

set(KACCOUNTAUTOCONFIG_LIB_VERSION "1.0.0")
find_package(KF6AccountAutoconfig ${KACCOUTAUTOCONFIG_LIB_VERSION} CONFIG REQUIRED)

add_definitions(-DTRANSLATION_DOMAIN=\"konlineaccounts_pimautoconfig\")

kcoreaddons_add_plugin(pimautoconfig INSTALL_NAMESPACE "konlineaccounts/providers")

set(ADAPTORS_SRCS
        adaptors/helpers.h
        adaptors/imap.cpp
        adaptors/imap.h
)

target_sources(pimautoconfig PRIVATE pimautoconfig.cpp ${ADAPTORS_SRCS})

target_link_libraries(pimautoconfig
        PRIVATE
        accounts
        KF6::AccountAutoconfig
        Qt6Keychain::Qt6Keychain
)

ecm_qt_declare_logging_category(pimautoconfig
    HEADER debug.h
    IDENTIFIER LOG_KONLINEACCOUNTS_PIMAUTOCONFIG
    CATEGORY_NAME konlineaccounts.pimautoconfig
    DESCRIPTION "KOnlineAccounts PIM Autoconfig"
    EXPORT KOnlineAccounts
)

add_subdirectory(setup)
