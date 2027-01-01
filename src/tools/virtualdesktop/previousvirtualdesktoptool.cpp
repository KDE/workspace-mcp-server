/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "previousvirtualdesktoptool.h"
#include "common/toolutils.h"
#include "virtualdesktopdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

PreviousVirtualDesktopTool::PreviousVirtualDesktopTool() = default;
PreviousVirtualDesktopTool::~PreviousVirtualDesktopTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PreviousVirtualDesktopTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"virtual_desktop_previous"_s,
        i18n("Previous Virtual Desktop"),
        u"Switch to the previous virtual desktop, in the order listed by virtual_desktop_get_count (wraps around if enabled in KWin)"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify);
    ToolUtils::addToolMeta(tool, ToolUtils::VirtualDesktop);
    return tool;
}

void PreviousVirtualDesktopTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(VirtualDesktopDBus::previousDesktop(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to switch to the previous virtual desktop: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(i18n("Switched to the previous virtual desktop"));
    });
}
