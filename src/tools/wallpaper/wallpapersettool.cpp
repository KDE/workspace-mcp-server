/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "wallpapersettool.h"
#include "common/toolutils.h"
#include "wallpaperdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDir>
#include <QJsonValue>
#include <QUrl>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

WallpaperSetTool::WallpaperSetTool() = default;
WallpaperSetTool::~WallpaperSetTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool WallpaperSetTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"plasma_wallpaper_set"_s,
        i18n("Set Wallpaper"),
        u"Set the image used as wallpaper on a screen"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{
            {u"image"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(u"string"_s,
                                                                                        u"Absolute path or URL (e.g. file:///...) of the image to use"_s)},
            {u"screen"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(u"integer"_s,
                                                                                        u"Screen number, starting at 0. Defaults to 0 (the first screen)"_s)}},
        {u"image"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void WallpaperSetTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QMap<QString, QJsonValue> arguments = call->arguments();
    const QJsonValue imageValue = arguments.value(u"image"_s);
    const QString image = imageValue.toString().trimmed();
    if (!imageValue.isString() || image.isEmpty()) {
        call->finishWithText(i18n("Argument image must be a non-empty string"), true);
        return;
    }
    const QUrl url = QDir::isAbsolutePath(image) ? QUrl::fromLocalFile(image) : QUrl(image);
    if (!url.isValid() || url.scheme().isEmpty()) {
        call->finishWithText(i18n("Argument image must be an absolute path or a URL"), true);
        return;
    }

    const std::optional<uint> screen = WallpaperDBus::screenFromArgument(arguments.value(u"screen"_s));
    if (!screen) {
        call->finishWithText(i18n("Argument screen must be an integer between 0 and %1", WallpaperDBus::maximumScreen), true);
        return;
    }

    const QVariantMap parameters{{u"Image"_s, url.toString()}};
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(WallpaperDBus::setWallpaper(u"org.kde.image"_s, parameters, *screen), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, url, screen = *screen](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to call Plasma setWallpaper: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(i18n("Wallpaper of screen %1 set to %2", screen, url.toDisplayString()));
    });
}
