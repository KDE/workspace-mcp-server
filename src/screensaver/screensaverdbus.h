/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QDBusPendingCall>
#include <QList>
#include <QString>
#include <QVariantMap>

class QDBusMessage;

namespace ScreenSaverDBus
{
[[nodiscard]] QDBusPendingCall setCurrentDesktop(const QString &id);
}
