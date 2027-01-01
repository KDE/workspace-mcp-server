/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "wallpaperdbus.h"
#include <QDBusConnection>
#include <QDBusMessage>
#include <QJsonValue>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolArguments>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString service = u"org.kde.plasmashell"_s;
const QString path = u"/PlasmaShell"_s;
const QString interface = u"org.kde.PlasmaShell"_s;
}

QDBusPendingCall WallpaperDBus::wallpaper(uint screen)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"wallpaper"_s);
    message.setArguments({screen});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall WallpaperDBus::setWallpaper(const QString &plugin, const QVariantMap &parameters, uint screen)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"setWallpaper"_s);
    message.setArguments({plugin, parameters, screen});
    return QDBusConnection::sessionBus().asyncCall(message);
}

std::optional<uint> WallpaperDBus::screenFromArgument(const QJsonValue &value)
{
    if (value.isUndefined() || value.isNull()) {
        return 0;
    }
    const std::optional<qint64> screen = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolArguments::integer(value);
    if (!screen || *screen < 0 || *screen > maximumScreen) {
        return std::nullopt;
    }
    return static_cast<uint>(*screen);
}
