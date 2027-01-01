/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "plasmashelltogglewidgetexplorertool.h"
#include "common/toolutils.h"
#include "plasmashelldbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

PlasmaShellToggleWidgetExplorerTool::PlasmaShellToggleWidgetExplorerTool() = default;
PlasmaShellToggleWidgetExplorerTool::~PlasmaShellToggleWidgetExplorerTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PlasmaShellToggleWidgetExplorerTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"plasma_toggle_widget_explorer"_s,
        i18n("Plasma Toggle Widget Explorer"),
        u"Open or close the Plasma widget explorer (panel to add widgets to the desktop or a panel)"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify);
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void PlasmaShellToggleWidgetExplorerTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(PlasmaShellDBus::toggleWidgetExplorer(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to toggle the Plasma widget explorer: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(i18n("Plasma widget explorer toggled"));
    });
}
