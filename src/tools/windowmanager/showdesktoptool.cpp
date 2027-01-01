/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "showdesktoptool.h"
#include "common/toolutils.h"
#include "windowmanagerdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolArguments>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

ShowDesktopTool::ShowDesktopTool() = default;
ShowDesktopTool::~ShowDesktopTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool ShowDesktopTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"window_manager_show_desktop"_s,
        i18n("Show Desktop"),
        u"Show the desktop by minimizing all windows, or restore the windows"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{
            {u"show"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(u"boolean"_s,
                                                                                        u"Set to true to show the desktop, false to restore the windows"_s)}},
        {u"show"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::WindowManager);
    return tool;
}

void ShowDesktopTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const std::optional<bool> boolValue = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolArguments::boolean(call->arguments().value(u"show"_s));
    if (!boolValue) {
        call->finishWithText(i18n("Argument show must be a boolean"), true);
        return;
    }
    const bool show = *boolValue;
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(WindowManagerDBus::showDesktop(show), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, show](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to call KWin showDesktop: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(show ? i18n("Desktop shown") : i18n("Windows restored"));
    });
}
