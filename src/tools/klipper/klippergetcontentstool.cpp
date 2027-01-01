/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "klippergetcontentstool.h"
#include "common/toolutils.h"
#include "klipperdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

KlipperGetContentsTool::KlipperGetContentsTool() = default;
KlipperGetContentsTool::~KlipperGetContentsTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool KlipperGetContentsTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"plasma_clipboard_get_contents"_s,
                                                                               i18n("Get Clipboard Contents"),
                                                                               u"Return the current text contents of the clipboard"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void KlipperGetContentsTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(KlipperDBus::getClipboardContents(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QString> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to call Klipper getClipboardContents: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(reply.value());
    });
}
