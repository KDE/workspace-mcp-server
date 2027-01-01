/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "activitieslisttool.h"
#include "activitiesdbus.h"
#include "common/toolutils.h"
#include <KLocalizedString>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;
namespace
{
void listActivities(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call, const QString &current)
{
    auto watcher = new QDBusPendingCallWatcher(ActivitiesDBus::listActivities(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, current](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        if (watcher->isError()) {
            call->finishWithText(i18n("Unable to list activities: %1", watcher->error().message()), true);
            return;
        }
        const QList<ActivitiesDBus::ActivityData> activities = ActivitiesDBus::activitiesFromReply(watcher->reply());
        QStringList lines;
        lines.reserve(activities.count() + 1);
        lines.append(u"Activities: %1"_s.arg(activities.count()));
        for (const ActivitiesDBus::ActivityData &activity : activities) {
            QString line = u"- %1 (id: %2, state: %3)"_s.arg(activity.name, activity.id, ActivitiesDBus::stateName(activity.state));
            if (!activity.description.isEmpty()) {
                line += u", description: %1"_s.arg(activity.description);
            }
            if (activity.id == current) {
                line += u" (current)"_s;
            }
            lines.append(line);
        }
        call->finishWithText(lines.join(u'\n'));
    });
}
}

ActivitiesListTool::ActivitiesListTool() = default;
ActivitiesListTool::~ActivitiesListTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool ActivitiesListTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"activities_list"_s,
        i18n("List Activities"),
        u"Return the Plasma activities, their ids, names, descriptions, states and the current one"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::Activities);
    return tool;
}

void ActivitiesListTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(ActivitiesDBus::currentActivity(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QString> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to query the current activity: %1", reply.error().message()), true);
            return;
        }
        listActivities(call, reply.value());
    });
}
