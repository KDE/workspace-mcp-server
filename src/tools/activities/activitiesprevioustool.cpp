/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "activitiesprevioustool.h"
#include "activitiesdbus.h"
#include "common/toolutils.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

ActivitiesPreviousTool::ActivitiesPreviousTool() = default;
ActivitiesPreviousTool::~ActivitiesPreviousTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool ActivitiesPreviousTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"activities_previous"_s,
                                                                               i18n("Previous Activity"),
                                                                               u"Switch to the previous activity, in the order listed by activities_list"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify);
    ToolUtils::addToolMeta(tool, ToolUtils::Activities);
    return tool;
}

void ActivitiesPreviousTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(ActivitiesDBus::previousActivity(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<bool> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to switch to the previous activity: %1", reply.error().message()), true);
            return;
        }
        if (!reply.value()) {
            call->finishWithText(i18n("Unable to switch to the previous activity"), true);
            return;
        }
        call->finishWithText(i18n("Switched to the previous activity"));
    });
}
