/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "windowmanagerdbus.h"
#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QJsonValue>
#include <QSet>
#include <QUuid>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString service = u"org.kde.KWin"_s;
const QString path = u"/KWin"_s;
const QString interface = u"org.kde.KWin"_s;
const QString runnerPath = u"/WindowsRunner"_s;
const QString runnerInterface = u"org.kde.krunner1"_s;

// Match ids are "<action>_<window id>"
[[nodiscard]] QString matchIdPrefix(WindowManagerDBus::WindowAction action)
{
    return QString::number(static_cast<int>(action)) + u'_';
}
}

QDBusPendingCall WindowManagerDBus::showDesktop(bool show)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"showDesktop"_s);
    message.setArguments({show});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall WindowManagerDBus::fetchWindows()
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, runnerPath, runnerInterface, u"Match"_s);
    // Keywords are translated by KWin; an empty term matches all windows in any language
    message.setArguments({QString()});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QList<WindowManagerDBus::WindowData> WindowManagerDBus::windowsFromReply(const QDBusMessage &reply)
{
    QList<WindowData> windows;
    if (!reply.signature().startsWith("a(ss"_L1)) {
        return windows;
    }
    const QString prefix = matchIdPrefix(WindowAction::Activate);
    QSet<QString> ids;
    const QDBusArgument argument = reply.arguments().constFirst().value<QDBusArgument>();
    argument.beginArray();
    while (!argument.atEnd()) {
        QString matchId;
        QString title;
        argument.beginStructure();
        argument >> matchId >> title;
        argument.endStructure();
        // Virtual desktops are listed too, and a window is listed again for each of its desktops
        if (!matchId.startsWith(prefix)) {
            continue;
        }
        const QString id = matchId.mid(prefix.size());
        if (ids.contains(id)) {
            continue;
        }
        ids.insert(id);
        windows.append({.id = id, .title = title.simplified()});
    }
    argument.endArray();
    return windows;
}

std::optional<QString> WindowManagerDBus::windowIdFromArgument(const QJsonValue &value)
{
    const QUuid uuid = QUuid::fromString(value.toString().trimmed());
    if (uuid.isNull()) {
        return std::nullopt;
    }
    return uuid.toString();
}

QDBusPendingCall WindowManagerDBus::windowInfo(const QString &id)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"getWindowInfo"_s);
    message.setArguments({id});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall WindowManagerDBus::runAction(WindowAction action, const QString &id)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, runnerPath, runnerInterface, u"Run"_s);
    message.setArguments({QString(matchIdPrefix(action) + id), QString()});
    return QDBusConnection::sessionBus().asyncCall(message);
}
