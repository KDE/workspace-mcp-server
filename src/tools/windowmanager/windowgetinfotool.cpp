/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "windowgetinfotool.h"
#include "common/toolutils.h"
#include "tools/virtualdesktop/virtualdesktopdbus.h"
#include "windowmanagerdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

WindowGetInfoTool::WindowGetInfoTool() = default;
WindowGetInfoTool::~WindowGetInfoTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool WindowGetInfoTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"window_manager_get_info"_s,
        i18n("Get Window Information"),
        u"Return the application, title, geometry, virtual desktops and state of a window as a JSON object. An empty list of virtual desktops means all desktops"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly,
        QMap<QString, QJsonObject>{
            {u"window"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(u"string"_s, u"Id of the window, as listed by window_manager_list"_s)}},
        {u"window"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::WindowManager);
    return tool;
}

void WindowGetInfoTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const std::optional<QString> id = WindowManagerDBus::windowIdFromArgument(call->arguments().value(u"window"_s));
    if (!id) {
        call->finishWithText(i18n("Argument window must be a window id"), true);
        return;
    }
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(WindowManagerDBus::windowInfo(*id), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, id = *id](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QVariantMap> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to get window information: %1", reply.error().message()), true);
            return;
        }
        const QVariantMap info = reply.value();
        if (info.isEmpty()) {
            call->finishWithText(i18n("No window found with id %1", id), true);
            return;
        }
        auto desktopWatcher = new QDBusPendingCallWatcher(VirtualDesktopDBus::fetchState(), call);
        QObject::connect(desktopWatcher, &QDBusPendingCallWatcher::finished, call, [call, id, info](QDBusPendingCallWatcher *desktopWatcher) {
            desktopWatcher->deleteLater();
            const QDBusPendingReply<QVariantMap> desktopReply = *desktopWatcher;
            if (desktopReply.isError()) {
                call->finishWithText(i18n("Unable to query KWin virtual desktops: %1", desktopReply.error().message()), true);
                return;
            }
            const VirtualDesktopDBus::State state = VirtualDesktopDBus::stateFromProperties(desktopReply.value());
            const QStringList desktopIds = info.value(u"desktops"_s).toStringList();
            QJsonArray desktops;
            for (const VirtualDesktopDBus::DesktopData &desktop : state.desktops) {
                if (desktopIds.contains(desktop.id)) {
                    desktops.append(QJsonObject{{u"number"_s, desktop.position + 1}, {u"name"_s, desktop.name}});
                }
            }
            const QJsonObject result{
                {u"id"_s, id},
                {u"title"_s, info.value(u"caption"_s).toString()},
                {u"application"_s, info.value(u"desktopFile"_s).toString()},
                {u"windowClass"_s, info.value(u"resourceClass"_s).toString()},
                {u"x"_s, info.value(u"x"_s).toDouble()},
                {u"y"_s, info.value(u"y"_s).toDouble()},
                {u"width"_s, info.value(u"width"_s).toDouble()},
                {u"height"_s, info.value(u"height"_s).toDouble()},
                {u"virtualDesktops"_s, desktops},
                {u"minimized"_s, info.value(u"minimized"_s).toBool()},
                {u"maximizedHorizontally"_s, info.value(u"maximizeHorizontal"_s).toInt() != 0},
                {u"maximizedVertically"_s, info.value(u"maximizeVertical"_s).toInt() != 0},
                {u"fullscreen"_s, info.value(u"fullscreen"_s).toBool()},
                {u"keepAbove"_s, info.value(u"keepAbove"_s).toBool()},
                {u"keepBelow"_s, info.value(u"keepBelow"_s).toBool()},
            };
            call->finishWithText(QString::fromUtf8(QJsonDocument(result).toJson(QJsonDocument::Compact)));
        });
    });
}
