/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "wallpaperlisttool.h"
#include "common/toolutils.h"
#include <KLocalizedString>
#include <KPluginMetaData>
#include <QDir>
#include <QFileInfo>
#include <QSet>
#include <QStandardPaths>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

#include <algorithm>

using namespace Qt::Literals::StringLiterals;

namespace
{
struct Wallpaper {
    QString name;
    QString path;
};

QList<Wallpaper> availableWallpapers()
{
    const QStringList imageFilters{u"*.png"_s, u"*.jpg"_s, u"*.jpeg"_s, u"*.webp"_s, u"*.avif"_s, u"*.jxl"_s, u"*.svg"_s, u"*.svgz"_s};
    QList<Wallpaper> wallpapers;
    QSet<QString> seenEntries;
    // Ordered from the most local (user) directory: it overrides system wallpapers with the same entry name
    const QStringList directories = QStandardPaths::locateAll(QStandardPaths::GenericDataLocation, u"wallpapers"_s, QStandardPaths::LocateDirectory);
    for (const QString &directory : directories) {
        const QDir dir(directory);
        // Wallpaper packages: a directory with contents/images and an optional metadata.json
        const QFileInfoList packages = dir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot);
        for (const QFileInfo &package : packages) {
            if (!QFileInfo(package.filePath() + "/contents/images"_L1).isDir() || seenEntries.contains(package.fileName())) {
                continue;
            }
            seenEntries.insert(package.fileName());
            const KPluginMetaData metaData = KPluginMetaData::fromJsonFile(package.filePath() + "/metadata.json"_L1);
            const QString name = metaData.name().isEmpty() ? package.fileName() : metaData.name();
            wallpapers.append({name, package.absoluteFilePath()});
        }
        const QFileInfoList images = dir.entryInfoList(imageFilters, QDir::Files);
        for (const QFileInfo &image : images) {
            if (seenEntries.contains(image.fileName())) {
                continue;
            }
            seenEntries.insert(image.fileName());
            wallpapers.append({image.completeBaseName(), image.absoluteFilePath()});
        }
    }
    std::sort(wallpapers.begin(), wallpapers.end(), [](const Wallpaper &left, const Wallpaper &right) {
        return QString::localeAwareCompare(left.name, right.name) < 0;
    });
    return wallpapers;
}
}

WallpaperListTool::WallpaperListTool() = default;
WallpaperListTool::~WallpaperListTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool WallpaperListTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"plasma_wallpaper_list"_s,
        i18n("List Wallpapers"),
        u"Return the installed wallpapers (packages and images) with their name and path. The path can be passed as image to plasma_wallpaper_set"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void WallpaperListTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QList<Wallpaper> wallpapers = availableWallpapers();

    QStringList lines;
    lines.reserve(wallpapers.count() + 1);
    lines.append(u"Wallpapers: %1"_s.arg(wallpapers.count()));
    for (const Wallpaper &wallpaper : wallpapers) {
        lines.append(u"- %1: %2"_s.arg(wallpaper.name, wallpaper.path));
    }
    call->finishWithText(lines.join(u'\n'));
}
