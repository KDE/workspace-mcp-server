# SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause
add_definitions(-DTRANSLATION_DOMAIN=\"kdeworkspacemcp\")

add_executable(kdeworkspacemcp)
target_compile_definitions(kdeworkspacemcp PRIVATE KDE_WORKSPACE_MCP_VERSION="${PROJECT_VERSION}")
ecm_qt_declare_logging_category(kdeworkspacemcp HEADER kdeworkspacemcp_debug.h IDENTIFIER KDE_WORKSPACE_MCP_LOG
    CATEGORY_NAME org.kde.kdeworkspacemcp DESCRIPTION "kde workspace mcp" EXPORT KDEWORKSPACEMCP
)

target_sources(
    kdeworkspacemcp
    PRIVATE
        main.cpp
        kdeworkspacemcpprotocolmanager.h
        kdeworkspacemcpprotocolmanager.cpp
        common/toolbase.h
        common/toolbase.cpp
        common/toolutils.cpp
        common/toolutils.h
        common/plasmaapplyprocess.h
        common/plasmaapplyprocess.cpp
        virtualdesktop/virtualdesktopdbus.h
        virtualdesktop/virtualdesktopdbus.cpp
        virtualdesktop/virtualdesktopcounttool.h
        virtualdesktop/virtualdesktopcounttool.cpp
        virtualdesktop/setvirtualdesktopcounttool.h
        virtualdesktop/setvirtualdesktopcounttool.cpp
        virtualdesktop/switchvirtualdesktoptool.h
        virtualdesktop/switchvirtualdesktoptool.cpp
        virtualdesktop/setvirtualdesktopnametool.h
        virtualdesktop/setvirtualdesktopnametool.cpp
        virtualdesktop/createvirtualdesktoptool.h
        virtualdesktop/createvirtualdesktoptool.cpp
        virtualdesktop/removevirtualdesktoptool.h
        virtualdesktop/removevirtualdesktoptool.cpp
        screensaver/screensaverdbus.cpp
        screensaver/screensaverdbus.h
        screensaver/locktool.cpp
        screensaver/locktool.h
        screensaver/screensavergetactivetool.cpp
        screensaver/screensavergetactivetool.h
        screensaver/screensaversetactivetool.cpp
        screensaver/screensaversetactivetool.h
        activities/activitiesdbus.h
        activities/activitiesdbus.cpp
        activities/activitieslisttool.h
        activities/activitieslisttool.cpp
        activities/activitiesswitchtool.h
        activities/activitiesswitchtool.cpp
        activities/activitiesnexttool.h
        activities/activitiesnexttool.cpp
        activities/activitiesprevioustool.h
        activities/activitiesprevioustool.cpp
        activities/activitiescreatetool.h
        activities/activitiescreatetool.cpp
        activities/activitiessetnametool.h
        activities/activitiessetnametool.cpp
        activities/activitiessetdescriptiontool.h
        activities/activitiessetdescriptiontool.cpp
        activities/activitiesremovetool.h
        activities/activitiesremovetool.cpp
        windowmanager/windowmanagerdbus.h
        windowmanager/windowmanagerdbus.cpp
        windowmanager/showdesktoptool.h
        windowmanager/showdesktoptool.cpp
        colorscheme/colorschemegetthemestool.h
        colorscheme/colorschemegetthemestool.cpp
        colorscheme/colorschemesetthemetool.h
        colorscheme/colorschemesetthemetool.cpp
        desktoptheme/desktopthemegetthemestool.h
        desktoptheme/desktopthemegetthemestool.cpp
        desktoptheme/desktopthemesetthemetool.h
        desktoptheme/desktopthemesetthemetool.cpp
        cursortheme/cursorthemegetthemestool.h
        cursortheme/cursorthemegetthemestool.cpp
        cursortheme/cursorthemesetthemetool.h
        cursortheme/cursorthemesetthemetool.cpp
        klipper/klipperdbus.h
        klipper/klipperdbus.cpp
        klipper/klippergetcontentstool.h
        klipper/klippergetcontentstool.cpp
        klipper/klippersetcontentstool.h
        klipper/klippersetcontentstool.cpp
        klipper/klippergethistorytool.h
        klipper/klippergethistorytool.cpp
        klipper/klipperclearhistorytool.h
        klipper/klipperclearhistorytool.cpp
        kdeworkspacemcpcommandlineparser.h
        kdeworkspacemcpcommandlineparser.cpp
)

target_link_libraries(
    kdeworkspacemcp
    KF6::TextAutoGenerateTextMcpProtocolCore
    KF6::I18n
    KF6::CoreAddons
    KF6::ConfigCore
    KF6::Crash
    KF6::DBusAddons
    Qt::DBus
)

install(
    TARGETS
        kdeworkspacemcp
        ${KDE_INSTALL_TARGETS_DEFAULT_ARGS}
)

add_subdirectory(data)
add_subdirectory(kcm)

if(BUILD_TESTING)
    add_subdirectory(autotests)
endif()
