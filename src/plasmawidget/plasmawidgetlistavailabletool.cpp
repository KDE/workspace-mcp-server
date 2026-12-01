/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "plasmawidgetlistavailabletool.h"
#include "common/toolutils.h"
#include <KLocalizedString>
#include <KPackage/PackageLoader>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

PlasmaWidgetListAvailableTool::PlasmaWidgetListAvailableTool() = default;
PlasmaWidgetListAvailableTool::~PlasmaWidgetListAvailableTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PlasmaWidgetListAvailableTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(i18n("List Available Plasma Widgets"),
                                                                               u"Return the installed Plasma widgets (applets) with their plugin id and name"_s,
                                                                               u"Return the available widgets."_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void PlasmaWidgetListAvailableTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QList<KPluginMetaData> applets = KPackage::PackageLoader::self()->listPackages(u"Plasma/Applet"_s);

    QStringList lines;
    lines.reserve(applets.count() + 1);
    lines.append(u"Plasma widgets: %1"_s.arg(applets.count()));
    for (const KPluginMetaData &metadata : applets) {
        lines.append(u"- %1 (%2)"_s.arg(metadata.pluginId(), metadata.name()));
    }
    call->finishWithText(lines.join(u'\n'));
}
