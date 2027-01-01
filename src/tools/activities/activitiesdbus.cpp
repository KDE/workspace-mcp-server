/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "activitiesdbus.h"
#include <KLocalizedString>
#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString activityManagerService = u"org.kde.ActivityManager"_s;
const QString activityManagerPath = u"/ActivityManager/Activities"_s;
const QString activityManagerInterface = u"org.kde.ActivityManager.Activities"_s;

[[nodiscard]] QDBusPendingCall callMethod(const QString &method, const QVariantList &arguments = {})
{
    QDBusMessage message = QDBusMessage::createMethodCall(activityManagerService, activityManagerPath, activityManagerInterface, method);
    message.setArguments(arguments);
    return QDBusConnection::sessionBus().asyncCall(message);
}
}

QDBusPendingCall ActivitiesDBus::listActivities()
{
    return callMethod(u"ListActivitiesWithInformation"_s);
}

QList<ActivitiesDBus::ActivityData> ActivitiesDBus::activitiesFromReply(const QDBusMessage &reply)
{
    // Signature a(ssssi): id, name, description, icon, state
    QList<ActivityData> activities;
    const QVariant value = reply.arguments().value(0);
    if (!value.canConvert<QDBusArgument>()) {
        return activities;
    }
    const QDBusArgument argument = value.value<QDBusArgument>();
    argument.beginArray();
    while (!argument.atEnd()) {
        ActivityData data;
        argument.beginStructure();
        argument >> data.id >> data.name >> data.description >> data.icon >> data.state;
        argument.endStructure();
        activities.append(data);
    }
    argument.endArray();
    return activities;
}

QString ActivitiesDBus::stateName(int state)
{
    // Values of KActivities::Info::State
    switch (state) {
    case 2:
        return i18n("running");
    case 3:
        return i18n("starting");
    case 4:
        return i18n("stopped");
    case 5:
        return i18n("stopping");
    default:
        return i18n("invalid");
    }
}

ActivitiesDBus::FindResult ActivitiesDBus::findActivity(const QList<ActivityData> &activities, const QString &activity)
{
    FindResult result;
    for (const ActivityData &data : activities) {
        if (data.id == activity) {
            result.activity = &data;
            return result;
        }
    }
    for (const ActivityData &data : activities) {
        if (data.name.compare(activity, Qt::CaseInsensitive) == 0) {
            if (result.activity) {
                result.activity = nullptr;
                result.error = i18n("Several activities are named \"%1\": use the activity id", activity);
                return result;
            }
            result.activity = &data;
        }
    }
    if (!result.activity) {
        result.error = i18n("No activity named \"%1\"", activity);
    }
    return result;
}

QDBusPendingCall ActivitiesDBus::currentActivity()
{
    return callMethod(u"CurrentActivity"_s);
}

QDBusPendingCall ActivitiesDBus::setCurrentActivity(const QString &id)
{
    return callMethod(u"SetCurrentActivity"_s, {id});
}

QDBusPendingCall ActivitiesDBus::nextActivity()
{
    return callMethod(u"NextActivity"_s);
}

QDBusPendingCall ActivitiesDBus::previousActivity()
{
    return callMethod(u"PreviousActivity"_s);
}

QDBusPendingCall ActivitiesDBus::addActivity(const QString &name)
{
    return callMethod(u"AddActivity"_s, {name});
}

QDBusPendingCall ActivitiesDBus::removeActivity(const QString &id)
{
    return callMethod(u"RemoveActivity"_s, {id});
}

QDBusPendingCall ActivitiesDBus::setActivityName(const QString &id, const QString &name)
{
    return callMethod(u"SetActivityName"_s, {id, name});
}

QDBusPendingCall ActivitiesDBus::setActivityDescription(const QString &id, const QString &description)
{
    return callMethod(u"SetActivityDescription"_s, {id, description});
}
