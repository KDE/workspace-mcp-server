/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "wallpapergettool.h"
#include "common/toolutils.h"
#include "wallpaperdbus.h"
#include <KLocalizedString>
#include <QDBusArgument>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

WallpaperGetTool::WallpaperGetTool() = default;
WallpaperGetTool::~WallpaperGetTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool WallpaperGetTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"plasma_wallpaper_get"_s,
        i18n("Get Wallpaper"),
        u"Return the wallpaper plugin and its configuration (for example Image) for a screen, as a JSON object"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly,
        QMap<QString, QJsonObject>{
            {u"screen"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(u"integer"_s,
                                                                                        u"Screen number, starting at 0. Defaults to 0 (the first screen)"_s)}},
        {});
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void WallpaperGetTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const std::optional<uint> screen = WallpaperDBus::screenFromArgument(call->arguments().value(u"screen"_s));
    if (!screen) {
        call->finishWithText(i18n("Argument screen must be an integer between 0 and %1", WallpaperDBus::maximumScreen), true);
        return;
    }
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(WallpaperDBus::wallpaper(*screen), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, screen = *screen](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QVariantMap> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to call Plasma wallpaper: %1", reply.error().message()), true);
            return;
        }
        const QVariantMap parameters = reply.value();
        if (parameters.isEmpty()) {
            call->finishWithText(i18n("No wallpaper found for screen %1", screen), true);
            return;
        }
        QJsonObject result;
        for (const auto &[key, value] : parameters.asKeyValueRange()) {
            // Skip default values and D-Bus structures (e.g. colors) which have no JSON representation
            if (key.endsWith("Default"_L1) || value.canConvert<QDBusArgument>()) {
                continue;
            }
            const QJsonValue jsonValue = QJsonValue::fromVariant(value);
            if (!jsonValue.isNull()) {
                result.insert(key, jsonValue);
            }
        }
        call->finishWithText(QString::fromUtf8(QJsonDocument(result).toJson(QJsonDocument::Compact)));
    });
}
