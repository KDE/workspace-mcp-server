/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "activitiessetdescriptiontool.h"
#include "activitiesdbus.h"
#include "common/toolutils.h"
#include <KLocalizedString>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;
namespace
{
void setDescription(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call,
                    const ActivitiesDBus::ActivityData &activity,
                    const QString &description)
{
    if (activity.description == description) {
        call->finishWithText(i18n("Activity \"%1\" already has this description", activity.name));
        return;
    }
    auto watcher = new QDBusPendingCallWatcher(ActivitiesDBus::setActivityDescription(activity.id, description), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, name = activity.name, description](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        if (watcher->isError()) {
            call->finishWithText(i18n("Unable to set activity description: %1", watcher->error().message()), true);
            return;
        }
        if (description.isEmpty()) {
            call->finishWithText(i18n("Description of activity \"%1\" cleared", name));
        } else {
            call->finishWithText(i18n("Description of activity \"%1\" set to \"%2\"", name, description));
        }
    });
}
}

ActivitiesSetDescriptionTool::ActivitiesSetDescriptionTool() = default;
ActivitiesSetDescriptionTool::~ActivitiesSetDescriptionTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool ActivitiesSetDescriptionTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"activities_set_description"_s,
        i18n("Set Activity Description"),
        u"Set the description of an activity"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{
            {u"activity"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(u"string"_s,
                                                                                        u"Id or name of the activity (as listed by activities_list)"_s)},
            {u"description"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                 u"string"_s,
                 u"New description of the activity, at most %1 characters; an empty string clears it"_s.arg(ActivitiesDBus::maximumDescriptionLength))}},
        {u"activity"_s, u"description"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::Activities);
    return tool;
}

void ActivitiesSetDescriptionTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QMap<QString, QJsonValue> arguments = call->arguments();
    const QJsonValue activityValue = arguments.value(u"activity"_s);
    const QString activity = activityValue.toString().trimmed();
    if (!activityValue.isString() || activity.isEmpty()) {
        call->finishWithText(i18n("Argument activity must be a non-empty string"), true);
        return;
    }
    const QJsonValue descriptionValue = arguments.value(u"description"_s);
    const QString description = descriptionValue.toString().trimmed();
    if (!descriptionValue.isString() || description.size() > ActivitiesDBus::maximumDescriptionLength) {
        call->finishWithText(i18n("Argument description must be a string of at most %1 characters", ActivitiesDBus::maximumDescriptionLength), true);
        return;
    }

    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(ActivitiesDBus::listActivities(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, activity, description](QDBusPendingCallWatcher *watcher) {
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
        setDescription(call, *result.activity, description);
    });
}
