/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QDBusPendingCall>
#include <QList>
#include <functional>

class QObject;
namespace PowerManagementDBus
{
[[nodiscard]] QDBusPendingCall smoothedBatteryRemainingTime();
[[nodiscard]] QDBusPendingCall chargeStartThreshold();
[[nodiscard]] QDBusPendingCall chargeStopThreshold();
[[nodiscard]] QDBusPendingCall isBatteryConservationModeEnabled();
[[nodiscard]] QDBusPendingCall isLidPresent();
[[nodiscard]] QDBusPendingCall isLidClosed();
/// Call finished once all calls are finished. Nothing is called if context is deleted before
void whenAllFinished(const QList<QDBusPendingCall> &calls, QObject *context, const std::function<void()> &finished);
}
