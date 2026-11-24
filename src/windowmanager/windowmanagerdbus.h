/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QDBusPendingCall>

namespace WindowManagerDBus
{
[[nodiscard]] QDBusPendingCall showDesktop(bool show);
}
