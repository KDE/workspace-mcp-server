/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "screensaverdbus.h"
#include <QDBusConnection>
#include <QDBusMessage>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString service = u"org.kde.screensaver"_s;
const QString path = u"/ScreenSaver"_s;
const QString interface = u"org.freedesktop.ScreenSaver"_s;
}

QDBusPendingCall ScreenSaverDBus::lock()
{
    const QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"Lock"_s);
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall ScreenSaverDBus::getActive()
{
    const QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"GetActive"_s);
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall ScreenSaverDBus::setActive(bool active)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"SetActive"_s);
    message.setArguments({active});
    return QDBusConnection::sessionBus().asyncCall(message);
}
