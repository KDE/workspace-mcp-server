/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "notificationsdbus.h"
#include <QDBusConnection>
#include <QDBusMessage>
#include <QVariantMap>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString service = u"org.freedesktop.Notifications"_s;
const QString path = u"/org/freedesktop/Notifications"_s;
const QString interface = u"org.freedesktop.Notifications"_s;
// Shown by Plasma as the application which enabled "Do not disturb"
const QString desktopEntry = u"org.kde.kdeworkspacemcp"_s;
}

QDBusPendingCall NotificationsDBus::inhibited()
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, u"org.freedesktop.DBus.Properties"_s, u"Get"_s);
    message.setArguments({interface, u"Inhibited"_s});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall NotificationsDBus::inhibit(const QString &reason)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"Inhibit"_s);
    message.setArguments({desktopEntry, reason, QVariantMap()});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall NotificationsDBus::unInhibit(uint cookie)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"UnInhibit"_s);
    message.setArguments({cookie});
    return QDBusConnection::sessionBus().asyncCall(message);
}
