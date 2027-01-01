/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "windowlisttool.h"
#include "common/toolutils.h"
#include "windowmanagerdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QStringList>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

WindowListTool::WindowListTool() = default;
WindowListTool::~WindowListTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool WindowListTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"window_manager_list"_s,
                                                                               i18n("List Windows"),
                                                                               u"Return the open windows with their id and title"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::WindowManager);
    return tool;
}

void WindowListTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(WindowManagerDBus::fetchWindows(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        if (watcher->isError()) {
            call->finishWithText(i18n("Unable to list windows: %1", watcher->error().message()), true);
            return;
        }
        const QList<WindowManagerDBus::WindowData> windows = WindowManagerDBus::windowsFromReply(watcher->reply());
        QStringList lines;
        lines.reserve(windows.count() + 1);
        lines.append(u"Windows: %1"_s.arg(windows.count()));
        for (const WindowManagerDBus::WindowData &window : windows) {
            lines.append(u"- %1: %2"_s.arg(window.id, window.title));
        }
        call->finishWithText(lines.join(u'\n'));
    });
}
