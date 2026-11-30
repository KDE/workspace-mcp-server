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

// Access to KWin virtual desktop manager (org.kde.KWin.VirtualDesktopManager)
namespace VirtualDesktopDBus
{
// KWin limits the number of virtual desktops (VirtualDesktopManager::maximum())
constexpr int maximumCount = 25;
// Desktop names are shown in pager and overview: keep them short
constexpr qsizetype maximumNameLength = 100;

struct DesktopData {
    int position = 0;
    QString id;
    QString name;
};

struct State {
    uint count = 0;
    uint rows = 0;
    QString current;
    QList<DesktopData> desktops;
};

// Asynchronously fetch all properties of the virtual desktop manager
[[nodiscard]] QDBusPendingCall fetchState();
// Parse the reply of fetchState()
[[nodiscard]] State stateFromProperties(const QVariantMap &properties);

[[nodiscard]] QDBusPendingCall createDesktop(uint position, const QString &name);
[[nodiscard]] QDBusPendingCall removeDesktop(const QString &id);
[[nodiscard]] QDBusPendingCall setCurrentDesktop(const QString &id);
[[nodiscard]] QDBusPendingCall setDesktopName(const QString &id, const QString &name);
// Switch to the next or previous desktop, wrapping around if enabled in KWin
[[nodiscard]] QDBusPendingCall nextDesktop();
[[nodiscard]] QDBusPendingCall previousDesktop();
}
