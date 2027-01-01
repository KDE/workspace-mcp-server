/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "activitiessetnametool.h"
#include "activitiesdbus.h"
#include "common/toolutils.h"
#include <KLocalizedString>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;
namespace
{
void renameActivity(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call, const ActivitiesDBus::ActivityData &activity, const QString &name)
{
    if (activity.name == name) {
        call->finishWithText(i18n("Activity is already named \"%1\"", name));
        return;
    }
    auto watcher = new QDBusPendingCallWatcher(ActivitiesDBus::setActivityName(activity.id, name), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, oldName = activity.name, name](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        if (watcher->isError()) {
            call->finishWithText(i18n("Unable to rename activity: %1", watcher->error().message()), true);
            return;
        }
        call->finishWithText(i18n("Activity \"%1\" renamed to \"%2\"", oldName, name));
    });
}
}

ActivitiesSetNameTool::ActivitiesSetNameTool() = default;
ActivitiesSetNameTool::~ActivitiesSetNameTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool ActivitiesSetNameTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"activities_set_name"_s,
        i18n("Set Activity Name"),
        u"Rename an activity"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{{u"activity"_s,
                                    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                                        u"string"_s,
                                        u"Id or current name of the activity to rename (as listed by activities_list)"_s)},
                                   {u"name"_s,
                                    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                                        u"string"_s,
                                        u"New name of the activity, not empty, at most %1 characters"_s.arg(ActivitiesDBus::maximumNameLength))}},
        {u"activity"_s, u"name"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::Activities);
    return tool;
}

void ActivitiesSetNameTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QMap<QString, QJsonValue> arguments = call->arguments();
    const QJsonValue activityValue = arguments.value(u"activity"_s);
    const QString activity = activityValue.toString().trimmed();
    if (!activityValue.isString() || activity.isEmpty()) {
        call->finishWithText(i18n("Argument activity must be a non-empty string"), true);
        return;
    }
    const QJsonValue nameValue = arguments.value(u"name"_s);
    const QString name = nameValue.toString().simplified();
    if (!nameValue.isString() || name.isEmpty() || name.size() > ActivitiesDBus::maximumNameLength) {
        call->finishWithText(i18n("Argument name must be a non-empty string of at most %1 characters", ActivitiesDBus::maximumNameLength), true);
        return;
    }

    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(ActivitiesDBus::listActivities(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, activity, name](QDBusPendingCallWatcher *watcher) {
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
        renameActivity(call, *result.activity, name);
    });
}
