/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "plasmashelltoggledashboardtool.h"
#include "common/toolutils.h"
#include "plasmashelldbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

PlasmaShellToggleDashboardTool::PlasmaShellToggleDashboardTool() = default;
PlasmaShellToggleDashboardTool::~PlasmaShellToggleDashboardTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PlasmaShellToggleDashboardTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"plasma_toggle_dashboard"_s,
                                                                               i18n("Plasma Toggle Dashboard"),
                                                                               u"Show or hide the Plasma dashboard (desktop widgets shown above all windows)"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify);
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void PlasmaShellToggleDashboardTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(PlasmaShellDBus::toggleDashboard(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to toggle the Plasma dashboard: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(i18n("Plasma dashboard toggled"));
    });
}
