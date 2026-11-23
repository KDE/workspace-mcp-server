/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "screensaverdbus.h"
#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusVariant>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString service = u"org.kde.KWin"_s;
const QString path = u"/VirtualDesktopManager"_s;
const QString interface = u"org.kde.KWin.VirtualDesktopManager"_s;
}

QDBusPendingCall ScreenSaverDBus::setCurrentDesktop(const QString &id)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, u"org.freedesktop.DBus.Properties"_s, u"Set"_s);
    message.setArguments({interface, u"current"_s, QVariant::fromValue(QDBusVariant(id))});
    return QDBusConnection::sessionBus().asyncCall(message);
}
