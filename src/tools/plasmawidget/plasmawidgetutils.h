/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <KPluginMetaData>
#include <QList>

namespace PlasmaWidgetUtils
{
/// Installed Plasma applets: KPackage ones and those compiled as binary plugins
[[nodiscard]] QList<KPluginMetaData> availableApplets();
[[nodiscard]] bool appletExists(const QString &pluginId);
}
