/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "plasmawidgetutils.h"
#include <KPackage/PackageLoader>

#include <algorithm>

using namespace Qt::Literals::StringLiterals;

QList<KPluginMetaData> PlasmaWidgetUtils::availableApplets()
{
    QList<KPluginMetaData> applets = KPackage::PackageLoader::self()->listPackages(u"Plasma/Applet"_s);
    // Applets compiled as binary plugins (QML embedded in the .so) have no KPackage directory
    const QList<KPluginMetaData> plugins = KPluginMetaData::findPlugins(u"plasma/applets"_s, {}, KPluginMetaData::AllowEmptyMetaData);
    for (const KPluginMetaData &plugin : plugins) {
        const bool alreadyListed = std::any_of(applets.cbegin(), applets.cend(), [&plugin](const KPluginMetaData &md) {
            return md.pluginId() == plugin.pluginId();
        });
        if (!alreadyListed) {
            applets.append(plugin);
        }
    }
    return applets;
}

bool PlasmaWidgetUtils::appletExists(const QString &pluginId)
{
    const QList<KPluginMetaData> applets = availableApplets();
    return std::any_of(applets.cbegin(), applets.cend(), [&pluginId](const KPluginMetaData &md) {
        return md.pluginId() == pluginId;
    });
}
