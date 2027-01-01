/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "virtualdesktopdbus.h"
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
const QString kwinPath = u"/KWin"_s;
const QString kwinInterface = u"org.kde.KWin"_s;

[[nodiscard]] QList<VirtualDesktopDBus::DesktopData> desktopsFromArgument(const QDBusArgument &argument)
{
    // Signature a(iss): position, id, name
    QList<VirtualDesktopDBus::DesktopData> desktops;
    argument.beginArray();
    while (!argument.atEnd()) {
        VirtualDesktopDBus::DesktopData data;
        argument.beginStructure();
        argument >> data.position >> data.id >> data.name;
        argument.endStructure();
        desktops.append(data);
    }
    argument.endArray();
    return desktops;
}
}

QDBusPendingCall VirtualDesktopDBus::fetchState()
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, u"org.freedesktop.DBus.Properties"_s, u"GetAll"_s);
    message.setArguments({interface});
    return QDBusConnection::sessionBus().asyncCall(message);
}

VirtualDesktopDBus::State VirtualDesktopDBus::stateFromProperties(const QVariantMap &properties)
{
    State state;
    state.count = properties.value(u"count"_s).toUInt();
    state.rows = properties.value(u"rows"_s).toUInt();
    state.current = properties.value(u"current"_s).toString();
    if (const QVariant desktops = properties.value(u"desktops"_s); desktops.canConvert<QDBusArgument>()) {
        state.desktops = desktopsFromArgument(desktops.value<QDBusArgument>());
    }
    return state;
}

QDBusPendingCall VirtualDesktopDBus::createDesktop(uint position, const QString &name)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"createDesktop"_s);
    message.setArguments({position, name});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall VirtualDesktopDBus::setDesktopName(const QString &id, const QString &name)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"setDesktopName"_s);
    message.setArguments({id, name});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall VirtualDesktopDBus::removeDesktop(const QString &id)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"removeDesktop"_s);
    message.setArguments({id});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall VirtualDesktopDBus::setCurrentDesktop(const QString &id)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, u"org.freedesktop.DBus.Properties"_s, u"Set"_s);
    message.setArguments({interface, u"current"_s, QVariant::fromValue(QDBusVariant(id))});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall VirtualDesktopDBus::nextDesktop()
{
    const QDBusMessage message = QDBusMessage::createMethodCall(service, kwinPath, kwinInterface, u"nextDesktop"_s);
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall VirtualDesktopDBus::previousDesktop()
{
    const QDBusMessage message = QDBusMessage::createMethodCall(service, kwinPath, kwinInterface, u"previousDesktop"_s);
    return QDBusConnection::sessionBus().asyncCall(message);
}
