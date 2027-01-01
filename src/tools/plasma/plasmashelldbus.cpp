/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "plasmashelldbus.h"
#include <QDBusConnection>
#include <QDBusMessage>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString plasmaShellService = u"org.kde.plasmashell"_s;
const QString plasmaShellPath = u"/PlasmaShell"_s;
const QString plasmaShellInterface = u"org.kde.PlasmaShell"_s;
}

QDBusPendingCall PlasmaShellDBus::editMode()
{
    QDBusMessage message = QDBusMessage::createMethodCall(plasmaShellService, plasmaShellPath, u"org.freedesktop.DBus.Properties"_s, u"Get"_s);
    message.setArguments({plasmaShellInterface, u"editMode"_s});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall PlasmaShellDBus::toggleWidgetExplorer()
{
    const QDBusMessage message = QDBusMessage::createMethodCall(plasmaShellService, plasmaShellPath, plasmaShellInterface, u"toggleWidgetExplorer"_s);
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall PlasmaShellDBus::toggleActivityManager()
{
    const QDBusMessage message = QDBusMessage::createMethodCall(plasmaShellService, plasmaShellPath, plasmaShellInterface, u"toggleActivityManager"_s);
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall PlasmaShellDBus::toggleDashboard()
{
    const QDBusMessage message = QDBusMessage::createMethodCall(plasmaShellService, plasmaShellPath, plasmaShellInterface, u"toggleDashboard"_s);
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall PlasmaShellDBus::immutable()
{
    const QDBusMessage message = QDBusMessage::createMethodCall(plasmaShellService, plasmaShellPath, plasmaShellInterface, u"immutable"_s);
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall PlasmaShellDBus::evaluateScript(const QString &script)
{
    QDBusMessage message = QDBusMessage::createMethodCall(plasmaShellService, plasmaShellPath, plasmaShellInterface, u"evaluateScript"_s);
    message.setArguments({script});
    return QDBusConnection::sessionBus().asyncCall(message);
}
