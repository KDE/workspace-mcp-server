/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "plasmawidgetaddtool.h"
#include "common/toolutils.h"
#include "plasmawidgetutils.h"
#include "tools/plasma/plasmashelldbus.h"
#include "tools/wallpaper/wallpaperdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

namespace
{
QString addWidgetScript(const QString &pluginId, uint screen)
{
    // JSON-encode the plugin id so it is a safe JavaScript string literal
    const QString quotedPluginId = QString::fromUtf8(QJsonDocument(QJsonArray{pluginId}).toJson(QJsonDocument::Compact));
    return uR"(var desktop = desktopForScreen(%1);
if (!desktop) {
    throw new Error("No desktop on screen %1");
}
var widget = desktop.addWidget(%2[0]);
if (widget instanceof Error) {
    throw widget;
}
)"_s.arg(QString::number(screen), quotedPluginId);
}
}

PlasmaWidgetAddTool::PlasmaWidgetAddTool() = default;
PlasmaWidgetAddTool::~PlasmaWidgetAddTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PlasmaWidgetAddTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"plasma_desktop_widget_add"_s,
        i18n("Add Plasma Desktop Widget"),
        u"Add a Plasma widget (applet) to the desktop of a screen. Fails when the widget is not installed or when Plasma is immutable"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{
            {u"plugin"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                 u"string"_s,
                 u"Plugin id of the widget (as listed by plasma_widget_list), e.g. org.kde.plasma.analogclock"_s)},
            {u"screen"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(u"integer"_s,
                                                                                        u"Screen number, starting at 0. Defaults to 0 (the first screen)"_s)}},
        {u"plugin"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void PlasmaWidgetAddTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QMap<QString, QJsonValue> arguments = call->arguments();
    const QJsonValue pluginValue = arguments.value(u"plugin"_s);
    const QString pluginId = pluginValue.toString().trimmed();
    if (!pluginValue.isString() || pluginId.isEmpty()) {
        call->finishWithText(i18n("Argument plugin must be a non-empty string"), true);
        return;
    }
    if (!PlasmaWidgetUtils::appletExists(pluginId)) {
        call->finishWithText(i18n("Plasma widget %1 is not installed", pluginId), true);
        return;
    }

    const std::optional<uint> screen = WallpaperDBus::screenFromArgument(arguments.value(u"screen"_s));
    if (!screen) {
        call->finishWithText(i18n("Argument screen must be an integer between 0 and %1", WallpaperDBus::maximumScreen), true);
        return;
    }

    // call is the parent: watchers are deleted if the client cancels the request
    auto immutableWatcher = new QDBusPendingCallWatcher(PlasmaShellDBus::immutable(), call);
    QObject::connect(immutableWatcher, &QDBusPendingCallWatcher::finished, call, [call, pluginId, screen = *screen](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<bool> immutableReply = *watcher;
        if (immutableReply.isError()) {
            call->finishWithText(i18n("Unable to query Plasma immutable: %1", immutableReply.error().message()), true);
            return;
        }
        if (immutableReply.value()) {
            call->finishWithText(i18n("Plasma is immutable (widgets are locked): unable to add widget %1", pluginId), true);
            return;
        }

        auto scriptWatcher = new QDBusPendingCallWatcher(PlasmaShellDBus::evaluateScript(addWidgetScript(pluginId, screen)), call);
        QObject::connect(scriptWatcher, &QDBusPendingCallWatcher::finished, call, [call, pluginId, screen](QDBusPendingCallWatcher *watcher) {
            watcher->deleteLater();
            const QDBusPendingReply<QString> reply = *watcher;
            if (reply.isError()) {
                call->finishWithText(i18n("Unable to add Plasma widget %1: %2", pluginId, reply.error().message()), true);
                return;
            }
            call->finishWithText(i18n("Plasma widget %1 added to the desktop of screen %2", pluginId, screen));
        });
    });
}
