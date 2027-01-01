/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "kwineffectsdbus.h"
#include <QDBusConnection>
#include <QDBusMessage>
#include <QJsonValue>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString service = u"org.kde.KWin"_s;
const QString path = u"/Effects"_s;
const QString interface = u"org.kde.kwin.Effects"_s;

[[nodiscard]] QDBusPendingCall callWithName(const QString &method, const QString &name)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, method);
    message.setArguments({name});
    return QDBusConnection::sessionBus().asyncCall(message);
}
}

QDBusPendingCall KWinEffectsDBus::fetchEffects()
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, u"org.freedesktop.DBus.Properties"_s, u"GetAll"_s);
    message.setArguments({interface});
    return QDBusConnection::sessionBus().asyncCall(message);
}

std::optional<QString> KWinEffectsDBus::effectFromArgument(const QJsonValue &value)
{
    if (!value.isString()) {
        return std::nullopt;
    }
    const QString name = value.toString().trimmed();
    if (name.isEmpty() || name.size() > maximumNameLength) {
        return std::nullopt;
    }
    return name;
}

QDBusPendingCall KWinEffectsDBus::loadEffect(const QString &name)
{
    return callWithName(u"loadEffect"_s, name);
}

QDBusPendingCall KWinEffectsDBus::unloadEffect(const QString &name)
{
    return callWithName(u"unloadEffect"_s, name);
}

QDBusPendingCall KWinEffectsDBus::toggleEffect(const QString &name)
{
    return callWithName(u"toggleEffect"_s, name);
}

QDBusPendingCall KWinEffectsDBus::isEffectLoaded(const QString &name)
{
    return callWithName(u"isEffectLoaded"_s, name);
}

QDBusPendingCall KWinEffectsDBus::isEffectSupported(const QString &name)
{
    return callWithName(u"isEffectSupported"_s, name);
}
