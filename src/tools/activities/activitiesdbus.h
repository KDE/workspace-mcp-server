/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QDBusPendingCall>
#include <QList>
#include <QString>

class QDBusMessage;

// Access to the activity manager (org.kde.ActivityManager.Activities)
namespace ActivitiesDBus
{
// Activity names are shown in the activity switcher: keep them short
constexpr qsizetype maximumNameLength = 100;
constexpr qsizetype maximumDescriptionLength = 1000;

struct ActivityData {
    QString id;
    QString name;
    QString description;
    QString icon;
    int state = 0;
};

// Asynchronously list activities with their information (reply signature a(ssssi))
[[nodiscard]] QDBusPendingCall listActivities();
// Parse the reply of listActivities()
[[nodiscard]] QList<ActivityData> activitiesFromReply(const QDBusMessage &reply);
// Translated name of an activity state
[[nodiscard]] QString stateName(int state);

struct FindResult {
    const ActivityData *activity = nullptr;
    // Error message when no activity, or more than one, matches
    QString error;
};
// Find an activity by id, or by name (case insensitive)
[[nodiscard]] FindResult findActivity(const QList<ActivityData> &activities, const QString &activity);

[[nodiscard]] QDBusPendingCall currentActivity();
[[nodiscard]] QDBusPendingCall setCurrentActivity(const QString &id);
[[nodiscard]] QDBusPendingCall nextActivity();
[[nodiscard]] QDBusPendingCall previousActivity();
[[nodiscard]] QDBusPendingCall addActivity(const QString &name);
[[nodiscard]] QDBusPendingCall removeActivity(const QString &id);
[[nodiscard]] QDBusPendingCall setActivityName(const QString &id, const QString &name);
[[nodiscard]] QDBusPendingCall setActivityDescription(const QString &id, const QString &description);
}
