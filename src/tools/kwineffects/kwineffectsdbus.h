/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QDBusPendingCall>
#include <QString>
#include <optional>

class QJsonValue;

// Access to KWin effects (org.kde.kwin.Effects)
namespace KWinEffectsDBus
{
// Effect ids are short plugin names (e.g. "zoom", "wobblywindows")
constexpr qsizetype maximumNameLength = 100;

// Asynchronously fetch all properties: listOfEffects, loadedEffects, activeEffects
[[nodiscard]] QDBusPendingCall fetchEffects();

// Effect id from a tool argument, or nullopt if it is not a valid non-empty string
[[nodiscard]] std::optional<QString> effectFromArgument(const QJsonValue &value);

[[nodiscard]] QDBusPendingCall loadEffect(const QString &name);
[[nodiscard]] QDBusPendingCall unloadEffect(const QString &name);
[[nodiscard]] QDBusPendingCall toggleEffect(const QString &name);
[[nodiscard]] QDBusPendingCall isEffectLoaded(const QString &name);
[[nodiscard]] QDBusPendingCall isEffectSupported(const QString &name);
}
