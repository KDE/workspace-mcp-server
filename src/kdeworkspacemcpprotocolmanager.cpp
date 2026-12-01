/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "kdeworkspacemcpprotocolmanager.h"
#include "activities/activitiescreatetool.h"
#include "activities/activitieslisttool.h"
#include "activities/activitiesnexttool.h"
#include "activities/activitiesprevioustool.h"
#include "activities/activitiesremovetool.h"
#include "activities/activitiessetdescriptiontool.h"
#include "activities/activitiessetnametool.h"
#include "activities/activitiesswitchtool.h"
#include "colorscheme/colorschemegetthemestool.h"
#include "colorscheme/colorschemesetthemetool.h"
#include "cursortheme/cursorthemegetthemestool.h"
#include "cursortheme/cursorthemesetthemetool.h"
#include "desktoptheme/desktopthemegetthemestool.h"
#include "desktoptheme/desktopthemesetthemetool.h"
#include "klipper/klipperclearhistorytool.h"
#include "klipper/klippergetcontentstool.h"
#include "klipper/klippergethistorytool.h"
#include "klipper/klippersetcontentstool.h"
#include "kwineffects/kwineffectsisloadedtool.h"
#include "kwineffects/kwineffectsissupportedtool.h"
#include "kwineffects/kwineffectslisttool.h"
#include "kwineffects/kwineffectsloadtool.h"
#include "kwineffects/kwineffectstoggletool.h"
#include "kwineffects/kwineffectsunloadtool.h"
#include "plasma/plasmashellgeteditmodetool.h"
#include "plasma/plasmashelltoggleactivitymanagertool.h"
#include "plasma/plasmashelltoggledashboardtool.h"
#include "plasma/plasmashelltogglewidgetexplorertool.h"
#include "plasmawidget/plasmawidgetlistavailabletool.h"
#include "screensaver/locktool.h"
#include "screensaver/screensavergetactivetool.h"
#include "screensaver/screensaversetactivetool.h"
#include "virtualdesktop/createvirtualdesktoptool.h"
#include "virtualdesktop/nextvirtualdesktoptool.h"
#include "virtualdesktop/previousvirtualdesktoptool.h"
#include "virtualdesktop/removevirtualdesktoptool.h"
#include "virtualdesktop/setvirtualdesktopcounttool.h"
#include "virtualdesktop/setvirtualdesktopnametool.h"
#include "virtualdesktop/switchvirtualdesktoptool.h"
#include "virtualdesktop/virtualdesktopcounttool.h"
#include "wallpaper/wallpapergettool.h"
#include "wallpaper/wallpapersettool.h"
#include "windowmanager/showdesktoptool.h"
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
constexpr int toolsPageSize = 50;
}

KdeWorkspaceMcpProtocolManager::KdeWorkspaceMcpProtocolManager(QObject *parent)
    : TextAutoGenerateTextMcpProtocolCore::McpProtocolServerProtocolManager{
          TextAutoGenerateTextMcpProtocolCore::McpProtocolPlugin::TransportType::StreamableHttp,
          parent}
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolImplementation serverInfo;
    serverInfo.setName(u"kde_workspace_mcp_protocol"_s);
    serverInfo.setVersion(u"1.0"_s);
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
}

KdeWorkspaceMcpProtocolManager::~KdeWorkspaceMcpProtocolManager() = default;

bool KdeWorkspaceMcpProtocolManager::start(const QString &url)
{
    if (url.isEmpty()) {
        const KConfigGroup group(KSharedConfig::openConfig(u"kdeworkspacemcprc"_s), u"General"_s);
        if (!group.readEntry("Enabled", false)) {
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
