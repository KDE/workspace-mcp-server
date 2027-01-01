/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "kdeworkspacemcpprotocolmanager.h"
#include "config-kde-workspace-mcp.h"
#include "kdeworkspacemcp_debug.h"
#include "tools/activities/activitiescreatetool.h"
#include "tools/activities/activitieslisttool.h"
#include "tools/activities/activitiesnexttool.h"
#include "tools/activities/activitiesprevioustool.h"
#include "tools/activities/activitiesremovetool.h"
#include "tools/activities/activitiessetdescriptiontool.h"
#include "tools/activities/activitiessetnametool.h"
#include "tools/activities/activitiesswitchtool.h"
#include "tools/colorscheme/colorschemegetthemestool.h"
#include "tools/colorscheme/colorschemesetthemetool.h"
#include "tools/cursortheme/cursorthemegetthemestool.h"
#include "tools/cursortheme/cursorthemesetthemetool.h"
#include "tools/desktoptheme/desktopthemegetthemestool.h"
#include "tools/desktoptheme/desktopthemesetthemetool.h"
#include "tools/klipper/klipperclearhistorytool.h"
#include "tools/klipper/klippergetcontentstool.h"
#include "tools/klipper/klippergethistorytool.h"
#include "tools/klipper/klippersetcontentstool.h"
#include "tools/kwineffects/kwineffectsisloadedtool.h"
#include "tools/kwineffects/kwineffectsissupportedtool.h"
#include "tools/kwineffects/kwineffectslisttool.h"
#include "tools/kwineffects/kwineffectsloadtool.h"
#include "tools/kwineffects/kwineffectstoggletool.h"
#include "tools/kwineffects/kwineffectsunloadtool.h"
#include "tools/notifications/notificationsgetinhibitedtool.h"
#include "tools/notifications/notificationsinhibittool.h"
#include "tools/notifications/notificationsuninhibittool.h"
#include "tools/plasma/plasmashellgeteditmodetool.h"
#include "tools/plasma/plasmashellimmutabletool.h"
#include "tools/plasma/plasmashelltoggleactivitymanagertool.h"
#include "tools/plasma/plasmashelltoggledashboardtool.h"
#include "tools/plasma/plasmashelltogglewidgetexplorertool.h"
#include "tools/plasmawidget/plasmawidgetaddtool.h"
#include "tools/plasmawidget/plasmawidgetlistavailabletool.h"
#include "tools/powermanagement/powermanagementbatteryremainingtimetool.h"
#include "tools/powermanagement/powermanagementchargethresholdstool.h"
#include "tools/powermanagement/powermanagementgetscreenbrightnesstool.h"
#include "tools/powermanagement/powermanagementlidstatetool.h"
#include "tools/powermanagement/powermanagementsetscreenbrightnesstool.h"
#include "tools/screensaver/locktool.h"
#include "tools/screensaver/screensavergetactivetool.h"
#include "tools/screensaver/screensaversetactivetool.h"
#include "tools/virtualdesktop/createvirtualdesktoptool.h"
#include "tools/virtualdesktop/nextvirtualdesktoptool.h"
#include "tools/virtualdesktop/previousvirtualdesktoptool.h"
#include "tools/virtualdesktop/removevirtualdesktoptool.h"
#include "tools/virtualdesktop/setvirtualdesktopcounttool.h"
#include "tools/virtualdesktop/setvirtualdesktopnametool.h"
#include "tools/virtualdesktop/switchvirtualdesktoptool.h"
#include "tools/virtualdesktop/virtualdesktopcounttool.h"
#include "tools/wallpaper/wallpapergettool.h"
#include "tools/wallpaper/wallpaperlisttool.h"
#include "tools/wallpaper/wallpapersettool.h"
#include "tools/windowmanager/showdesktoptool.h"
#include "tools/windowmanager/windowactivatetool.h"
#include "tools/windowmanager/windowclosetool.h"
#include "tools/windowmanager/windowgetinfotool.h"
#include "tools/windowmanager/windowlisttool.h"
#include <KConfigGroup>
#include <KLocalizedString>
#include <KSharedConfig>
#include <QCoreApplication>
#include <QUrl>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerUtils>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolSettings>

using namespace Qt::Literals::StringLiterals;

namespace
{
constexpr int toolsPageSize = 100;
}

KdeWorkspaceMcpProtocolManager::KdeWorkspaceMcpProtocolManager(QObject *parent)
    : TextAutoGenerateTextMcpProtocolCore::McpProtocolServerProtocolManager{
          TextAutoGenerateTextMcpProtocolCore::McpProtocolPlugin::TransportType::StreamableHttp,
          parent}
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolImplementation serverInfo;
    serverInfo.setName(u"kde_workspace_mcp_protocol"_s);
    serverInfo.setVersion(QLatin1String(KDE_WORKSPACE_MCP_VERSION));
    setServerInfo(serverInfo);
    setInstructions(i18n("Manage the KDE workspace"));
    setToolsPageSize(toolsPageSize);

    addTool(std::make_unique<VirtualDesktopCountTool>());
    addTool(std::make_unique<SetVirtualDesktopCountTool>());
    addTool(std::make_unique<SwitchVirtualDesktopTool>());
    addTool(std::make_unique<NextVirtualDesktopTool>());
    addTool(std::make_unique<PreviousVirtualDesktopTool>());
    addTool(std::make_unique<SetVirtualDesktopNameTool>());
    addTool(std::make_unique<CreateVirtualDesktopTool>());
    addTool(std::make_unique<RemoveVirtualDesktopTool>());
    addTool(std::make_unique<LockTool>());
    addTool(std::make_unique<ScreenSaverGetActiveTool>());
    addTool(std::make_unique<ScreenSaverSetActiveTool>());
    addTool(std::make_unique<ActivitiesListTool>());
    addTool(std::make_unique<ActivitiesSwitchTool>());
    addTool(std::make_unique<ActivitiesNextTool>());
    addTool(std::make_unique<ActivitiesPreviousTool>());
    addTool(std::make_unique<ActivitiesCreateTool>());
    addTool(std::make_unique<ActivitiesSetNameTool>());
    addTool(std::make_unique<ActivitiesSetDescriptionTool>());
    addTool(std::make_unique<ActivitiesRemoveTool>());
    addTool(std::make_unique<ShowDesktopTool>());
    addTool(std::make_unique<WindowListTool>());
    addTool(std::make_unique<WindowGetInfoTool>());
    addTool(std::make_unique<WindowActivateTool>());
    addTool(std::make_unique<WindowCloseTool>());
    addTool(std::make_unique<ColorSchemeGetThemesTool>());
    addTool(std::make_unique<ColorSchemeSetThemeTool>());
    addTool(std::make_unique<DesktopThemeGetThemesTool>());
    addTool(std::make_unique<DesktopThemeSetThemeTool>());
    addTool(std::make_unique<CursorThemeGetThemesTool>());
    addTool(std::make_unique<CursorThemeSetThemeTool>());
    addTool(std::make_unique<KlipperGetContentsTool>());
    addTool(std::make_unique<KlipperSetContentsTool>());
    addTool(std::make_unique<KlipperGetHistoryTool>());
    addTool(std::make_unique<KlipperClearHistoryTool>());
    addTool(std::make_unique<WallpaperGetTool>());
    addTool(std::make_unique<WallpaperSetTool>());
    addTool(std::make_unique<PlasmaShellGetEditModeTool>());
    addTool(std::make_unique<PlasmaShellToggleWidgetExplorerTool>());
    addTool(std::make_unique<PlasmaShellToggleActivityManagerTool>());
    addTool(std::make_unique<PlasmaShellToggleDashboardTool>());
    addTool(std::make_unique<KWinEffectsListTool>());
    addTool(std::make_unique<KWinEffectsLoadTool>());
    addTool(std::make_unique<KWinEffectsUnloadTool>());
    addTool(std::make_unique<KWinEffectsToggleTool>());
    addTool(std::make_unique<KWinEffectsIsLoadedTool>());
    addTool(std::make_unique<KWinEffectsIsSupportedTool>());
    addTool(std::make_unique<PlasmaWidgetListAvailableTool>());
    addTool(std::make_unique<PlasmaShellImmutableTool>());
    addTool(std::make_unique<PlasmaWidgetAddTool>());
    addTool(std::make_unique<NotificationsGetInhibitedTool>());
    addTool(std::make_unique<NotificationsInhibitTool>());
    addTool(std::make_unique<NotificationsUnInhibitTool>());
    addTool(std::make_unique<WallpaperListTool>());
    addTool(std::make_unique<PowerManagementBatteryRemainingTimeTool>());
    addTool(std::make_unique<PowerManagementChargeThresholdsTool>());
    addTool(std::make_unique<PowerManagementLidStateTool>());
    addTool(std::make_unique<PowerManagementGetScreenBrightnessTool>());
    addTool(std::make_unique<PowerManagementSetScreenBrightnessTool>());
}

KdeWorkspaceMcpProtocolManager::~KdeWorkspaceMcpProtocolManager() = default;

bool KdeWorkspaceMcpProtocolManager::start(const QString &url)
{
    if (url.isEmpty()) {
        const KConfigGroup group(KSharedConfig::openConfig(u"kdeworkspacemcprc"_s), u"General"_s);
        if (!group.readEntry("Enabled", false)) {
            qCWarning(KDE_WORKSPACE_MCP_LOG) << "kde workspace mcp is disabled. Reactivate it in systemsettings.";
            return false;
        }
        loadSettingsAndStart();
    } else {
        mUrlFromCommandLine = true;
        TextAutoGenerateTextMcpProtocolCore::McpProtocolSettings settings;
        settings.setServerUrl(QUrl(url));
        setSettings(settings);
        McpProtocolServerProtocolManager::start();
    }
    return true;
}

void KdeWorkspaceMcpProtocolManager::loadSettingsAndStart()
{
    const KSharedConfigPtr config = KSharedConfig::openConfig(u"kdeworkspacemcprc"_s);
    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::loadSettings(config,
                                                                              this,
                                                                              [this](const TextAutoGenerateTextMcpProtocolCore::McpProtocolSettings &settings) {
                                                                                  setSettings(settings);
                                                                                  McpProtocolServerProtocolManager::start();
                                                                              });
}

void KdeWorkspaceMcpProtocolManager::reload()
{
    // --url given on command line: config file is not used
    if (mUrlFromCommandLine) {
        return;
    }
    const KSharedConfigPtr config = KSharedConfig::openConfig(u"kdeworkspacemcprc"_s);
    config->reparseConfiguration();
    const KConfigGroup group(config, u"General"_s);
    stop();
    if (!group.readEntry("Enabled", false)) {
        QCoreApplication::quit();
        return;
    }
    loadSettingsAndStart();
}

#include "moc_kdeworkspacemcpprotocolmanager.cpp"
