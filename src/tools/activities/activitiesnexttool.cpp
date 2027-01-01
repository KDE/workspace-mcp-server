/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "activitiesnexttool.h"
#include "activitiesdbus.h"
#include "common/toolutils.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

ActivitiesNextTool::ActivitiesNextTool() = default;
ActivitiesNextTool::~ActivitiesNextTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool ActivitiesNextTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"activities_next"_s,
                                                                               i18n("Next Activity"),
                                                                               u"Switch to the next activity, in the order listed by activities_list"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify);
    ToolUtils::addToolMeta(tool, ToolUtils::Activities);
    return tool;
}

void ActivitiesNextTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(ActivitiesDBus::nextActivity(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<bool> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to switch to the next activity: %1", reply.error().message()), true);
            return;
        }
        if (!reply.value()) {
            call->finishWithText(i18n("Unable to switch to the next activity"), true);
            return;
        }
        call->finishWithText(i18n("Switched to the next activity"));
    });
}
