/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "klippersetcontentstool.h"
#include "common/toolutils.h"
#include "klipperdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QJsonValue>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

KlipperSetContentsTool::KlipperSetContentsTool() = default;
KlipperSetContentsTool::~KlipperSetContentsTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool KlipperSetContentsTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"plasma_clipboard_set_contents"_s,
        i18n("Set Clipboard Contents"),
        u"Replace the clipboard contents with the given text"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{
            {u"text"_s, TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(u"string"_s, u"Text to put in the clipboard"_s)}},
        {u"text"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void KlipperSetContentsTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QJsonValue value = call->arguments().value(u"text"_s);
    if (!value.isString()) {
        call->finishWithText(i18n("Argument text must be a string"), true);
        return;
    }
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(KlipperDBus::setClipboardContents(value.toString()), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to call Klipper setClipboardContents: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(i18n("Clipboard contents set"));
    });
}
