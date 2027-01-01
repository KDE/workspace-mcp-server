/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QDBusPendingCall>
#include <QString>

namespace NotificationsDBus
{
[[nodiscard]] QDBusPendingCall inhibited();
[[nodiscard]] QDBusPendingCall inhibit(const QString &reason);
[[nodiscard]] QDBusPendingCall unInhibit(uint cookie);
}
