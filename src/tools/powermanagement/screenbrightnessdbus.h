/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QDBusPendingCall>
#include <QList>
#include <QString>
#include <functional>

class QObject;
namespace ScreenBrightnessDBus
{
struct Display {
    QString name;
    QString label;
    bool internal = false;
    int brightness = 0;
    int maxBrightness = 0;
};

/// Fetch the displays which support brightness control. finished is called with an empty error on success.
/// Nothing is called if context is deleted before
void fetchDisplays(QObject *context, const std::function<void(const QList<Display> &displays, const QString &error)> &finished);
/// brightness is between 0 and Display::maxBrightness
[[nodiscard]] QDBusPendingCall setBrightness(const QString &displayName, int brightness);
[[nodiscard]] int percent(const Display &display);
[[nodiscard]] int brightnessFromPercent(const Display &display, int percent);
}
