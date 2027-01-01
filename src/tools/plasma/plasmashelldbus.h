/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QDBusPendingCall>
#include <QString>

namespace PlasmaShellDBus
{
[[nodiscard]] QDBusPendingCall editMode();
[[nodiscard]] QDBusPendingCall toggleWidgetExplorer();
[[nodiscard]] QDBusPendingCall toggleActivityManager();
[[nodiscard]] QDBusPendingCall toggleDashboard();
[[nodiscard]] QDBusPendingCall immutable();
[[nodiscard]] QDBusPendingCall evaluateScript(const QString &script);
}
