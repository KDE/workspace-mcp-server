# SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

kcoreaddons_add_plugin(kcm_kdeworkspacemcpserver INSTALL_NAMESPACE "plasma/kcms/systemsettings_qwidgets")

target_sources(
    kcm_kdeworkspacemcpserver
    PRIVATE
        kcm_kdeworkspacemcpserver.cpp
        kcm_kdeworkspacemcpserver.h
)

target_link_libraries(
    kcm_kdeworkspacemcpserver
    KF6::CoreAddons
    KF6::ConfigCore
    KF6::KCMUtils
    KF6::I18n
    KF6::TextAutoGenerateTextMcpProtocolCore
    KF6::TextAutoGenerateTextMcpProtocolWidgets
    Qt::DBus
    Qt::Widgets
)
