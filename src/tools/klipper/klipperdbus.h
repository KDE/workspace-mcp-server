/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QDBusPendingCall>
#include <QString>

namespace KlipperDBus
{
[[nodiscard]] QDBusPendingCall getClipboardContents();
[[nodiscard]] QDBusPendingCall setClipboardContents(const QString &text);
[[nodiscard]] QDBusPendingCall getClipboardHistory();
[[nodiscard]] QDBusPendingCall clearClipboardHistory();
}
