/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "plasmashelltoggleactivitymanagertool.h"
#include "common/toolutils.h"
#include "plasmashelldbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

PlasmaShellToggleActivityManagerTool::PlasmaShellToggleActivityManagerTool() = default;
PlasmaShellToggleActivityManagerTool::~PlasmaShellToggleActivityManagerTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PlasmaShellToggleActivityManagerTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"plasma_toggle_activity_manager"_s,
        i18n("Plasma Toggle Activity Manager"),
        u"Open or close the Plasma activity manager (panel to switch and manage activities)"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify);
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void PlasmaShellToggleActivityManagerTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(PlasmaShellDBus::toggleActivityManager(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to toggle the Plasma activity manager: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(i18n("Plasma activity manager toggled"));
    });
}
