/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QDBusPendingCall>
#include <QVariantMap>
#include <optional>

class QJsonValue;
namespace WallpaperDBus
{
constexpr uint maximumScreen = 255;
[[nodiscard]] QDBusPendingCall wallpaper(uint screen);
[[nodiscard]] QDBusPendingCall setWallpaper(const QString &plugin, const QVariantMap &parameters, uint screen);
/// Parse the optional "screen" argument: defaults to 0, std::nullopt when invalid
[[nodiscard]] std::optional<uint> screenFromArgument(const QJsonValue &value);
}
