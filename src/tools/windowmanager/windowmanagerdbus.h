/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QDBusPendingCall>
#include <QList>
#include <QString>
#include <cstdint>
#include <optional>

class QDBusMessage;
class QJsonValue;

namespace WindowManagerDBus
{
[[nodiscard]] QDBusPendingCall showDesktop(bool show);

struct WindowData {
    QString id;
    QString title;
};

// Values are the ones of the WindowsRunnerAction enum in KWin
enum class WindowAction : uint8_t {
    Activate = 0,
    Close = 1,
};

// Asynchronously fetch the normal windows (no panel, desktop or dialog)
[[nodiscard]] QDBusPendingCall fetchWindows();
// Parse the reply of fetchWindows()
[[nodiscard]] QList<WindowData> windowsFromReply(const QDBusMessage &reply);

// Window id from a tool argument, or nullopt if it is not a valid id
[[nodiscard]] std::optional<QString> windowIdFromArgument(const QJsonValue &value);

// The reply is an empty map if the window does not exist
[[nodiscard]] QDBusPendingCall windowInfo(const QString &id);
// KWin reports no error if the window does not exist
[[nodiscard]] QDBusPendingCall runAction(WindowAction action, const QString &id);
}
