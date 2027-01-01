/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "windowactivatetool.h"
#include "common/toolutils.h"
#include "windowmanagerdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>
#include <algorithm>

using namespace Qt::Literals::StringLiterals;

WindowActivateTool::WindowActivateTool() = default;
WindowActivateTool::~WindowActivateTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool WindowActivateTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"window_manager_activate"_s,
        i18n("Activate Window"),
        u"Bring a window to the front and give it the focus"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{
            {u"window"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(u"string"_s, u"Id of the window, as listed by window_manager_list"_s)}},
        {u"window"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::WindowManager);
    return tool;
}

void WindowActivateTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const std::optional<QString> id = WindowManagerDBus::windowIdFromArgument(call->arguments().value(u"window"_s));
    if (!id) {
        call->finishWithText(i18n("Argument window must be a window id"), true);
        return;
    }
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(WindowManagerDBus::fetchWindows(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, id = *id](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        if (watcher->isError()) {
            call->finishWithText(i18n("Unable to list windows: %1", watcher->error().message()), true);
            return;
        }
        const QList<WindowManagerDBus::WindowData> windows = WindowManagerDBus::windowsFromReply(watcher->reply());
        const auto it = std::ranges::find(windows, id, &WindowManagerDBus::WindowData::id);
        if (it == windows.cend()) {
            call->finishWithText(i18n("No window found with id %1", id), true);
            return;
        }
        auto runWatcher = new QDBusPendingCallWatcher(WindowManagerDBus::runAction(WindowManagerDBus::WindowAction::Activate, id), call);
        QObject::connect(runWatcher, &QDBusPendingCallWatcher::finished, call, [call, title = it->title](QDBusPendingCallWatcher *runWatcher) {
            runWatcher->deleteLater();
            if (runWatcher->isError()) {
                call->finishWithText(i18n("Unable to activate window \"%1\": %2", title, runWatcher->error().message()), true);
                return;
            }
            call->finishWithText(i18n("Window \"%1\" activated", title));
        });
    });
}
