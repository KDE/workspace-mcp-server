/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "klippergethistorytool.h"
#include "common/toolutils.h"
#include "klipperdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QJsonArray>
#include <QJsonDocument>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

KlipperGetHistoryTool::KlipperGetHistoryTool() = default;
KlipperGetHistoryTool::~KlipperGetHistoryTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool KlipperGetHistoryTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"plasma_clipboard_get_history"_s,
                                                                               i18n("Get Clipboard History"),
                                                                               u"Return the clipboard history as a JSON array of strings, most recent first"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void KlipperGetHistoryTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(KlipperDBus::getClipboardHistory(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QStringList> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to call Klipper getClipboardHistoryMenu: %1", reply.error().message()), true);
            return;
        }
        const QJsonDocument doc(QJsonArray::fromStringList(reply.value()));
        call->finishWithText(QString::fromUtf8(doc.toJson(QJsonDocument::Compact)));
    });
}
