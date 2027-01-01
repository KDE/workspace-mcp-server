/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "klipperclearhistorytool.h"
#include "common/toolutils.h"
#include "klipperdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

KlipperClearHistoryTool::KlipperClearHistoryTool() = default;
KlipperClearHistoryTool::~KlipperClearHistoryTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool KlipperClearHistoryTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"plasma_clipboard_clear_history"_s,
                                                                               i18n("Clear Clipboard History"),
                                                                               u"Clear the whole clipboard history"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify);
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void KlipperClearHistoryTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(KlipperDBus::clearClipboardHistory(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to call Klipper clearClipboardHistory: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(i18n("Clipboard history cleared"));
    });
}
