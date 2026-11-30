/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "plasmashelldbus.h"
#include <QDBusConnection>
#include <QDBusMessage>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString service = u"org.kde.plasmashell"_s;
const QString path = u"/PlasmaShell"_s;
const QString interface = u"org.kde.PlasmaShell"_s;
}

QDBusPendingCall PlasmaShellDBus::editMode()
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, u"org.freedesktop.DBus.Properties"_s, u"Get"_s);
    message.setArguments({interface, u"editMode"_s});
    return QDBusConnection::sessionBus().asyncCall(message);
}
