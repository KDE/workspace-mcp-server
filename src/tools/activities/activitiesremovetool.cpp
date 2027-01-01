/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "activitiesremovetool.h"
#include "activitiesdbus.h"
#include "common/toolutils.h"
#include <KLocalizedString>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;
namespace
{
void removeActivity(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call, const ActivitiesDBus::ActivityData &activity)
{
    auto watcher = new QDBusPendingCallWatcher(ActivitiesDBus::removeActivity(activity.id), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, name = activity.name](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        if (watcher->isError()) {
            call->finishWithText(i18n("Unable to remove activity: %1", watcher->error().message()), true);
            return;
        }
        call->finishWithText(i18n("Activity \"%1\" removed", name));
    });
}
}

ActivitiesRemoveTool::ActivitiesRemoveTool() = default;
ActivitiesRemoveTool::~ActivitiesRemoveTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool ActivitiesRemoveTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"activities_remove"_s,
        i18n("Remove Activity"),
        u"Remove an activity. The last remaining activity cannot be removed"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{{u"activity"_s,
                                    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                                        u"string"_s,
                                        u"Id or name of the activity to remove (as listed by activities_list)"_s)}},
        {u"activity"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::Activities);
    return tool;
}

void ActivitiesRemoveTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QJsonValue activityValue = call->arguments().value(u"activity"_s);
    const QString activity = activityValue.toString().trimmed();
    if (!activityValue.isString() || activity.isEmpty()) {
        call->finishWithText(i18n("Argument activity must be a non-empty string"), true);
        return;
    }

    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(ActivitiesDBus::listActivities(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, activity](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        if (watcher->isError()) {
            call->finishWithText(i18n("Unable to list activities: %1", watcher->error().message()), true);
            return;
        }
        const QList<ActivitiesDBus::ActivityData> activities = ActivitiesDBus::activitiesFromReply(watcher->reply());
        const ActivitiesDBus::FindResult result = ActivitiesDBus::findActivity(activities, activity);
        if (!result.activity) {
            call->finishWithText(result.error, true);
            return;
        }
        if (activities.count() == 1) {
            call->finishWithText(i18n("Activity \"%1\" is the last one and cannot be removed", result.activity->name), true);
            return;
        }
        removeActivity(call, *result.activity);
    });
}
