/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "windowclosetool.h"
#include "common/toolutils.h"
#include "windowmanagerdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>
#include <algorithm>

using namespace Qt::Literals::StringLiterals;

WindowCloseTool::WindowCloseTool() = default;
WindowCloseTool::~WindowCloseTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool WindowCloseTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"window_manager_close"_s,
        i18n("Close Window"),
        u"Ask a window to close. The application may ask the user to save changes first"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Destructive,
        QMap<QString, QJsonObject>{
            {u"window"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(u"string"_s, u"Id of the window, as listed by window_manager_list"_s)},
            {u"title"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                 u"string"_s,
                 u"Title of the window, as listed by window_manager_list. It is shown to the user in the confirmation and must match the window"_s)}},
        {u"window"_s, u"title"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::WindowManager);
    return tool;
}

void WindowCloseTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const std::optional<QString> id = WindowManagerDBus::windowIdFromArgument(call->arguments().value(u"window"_s));
    if (!id) {
        call->finishWithText(i18n("Argument window must be a window id"), true);
        return;
    }
    const QString title = call->arguments().value(u"title"_s).toString().simplified();
    if (title.isEmpty()) {
        call->finishWithText(i18n("Argument title must be a non-empty string"), true);
        return;
    }
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(WindowManagerDBus::fetchWindows(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, id = *id, title](QDBusPendingCallWatcher *watcher) {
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
        // The user confirmed the title, not the id
        if (it->title != title) {
            call->finishWithText(i18n("Title does not match: the window is now named \"%1\"", it->title), true);
            return;
        }
        auto runWatcher = new QDBusPendingCallWatcher(WindowManagerDBus::runAction(WindowManagerDBus::WindowAction::Close, id), call);
        QObject::connect(runWatcher, &QDBusPendingCallWatcher::finished, call, [call, title = it->title](QDBusPendingCallWatcher *runWatcher) {
            runWatcher->deleteLater();
            if (runWatcher->isError()) {
                call->finishWithText(i18n("Unable to close window \"%1\": %2", title, runWatcher->error().message()), true);
                return;
            }
            call->finishWithText(i18n("Window \"%1\" asked to close", title));
        });
    });
}
