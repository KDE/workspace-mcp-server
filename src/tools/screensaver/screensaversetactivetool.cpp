/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "screensaversetactivetool.h"
#include "common/toolutils.h"
#include "screensaverdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolArguments>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

ScreenSaverSetActiveTool::ScreenSaverSetActiveTool() = default;
ScreenSaverSetActiveTool::~ScreenSaverSetActiveTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool ScreenSaverSetActiveTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"screen_saver_set_active"_s,
        i18n("Screen Saver Set Active"),
        u"Activate the screen saver, which locks the screen"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{
            {u"active"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                 u"boolean"_s,
                 u"Set to true to activate the screen saver (locks the screen). Deactivation is not supported by KDE and is ignored"_s)}},
        {u"active"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::ScreenSaver);
    return tool;
}

void ScreenSaverSetActiveTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const std::optional<bool> boolValue = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolArguments::boolean(call->arguments().value(u"active"_s));
    if (!boolValue) {
        call->finishWithText(i18n("Argument active must be a boolean"), true);
        return;
    }
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(ScreenSaverDBus::setActive(*boolValue), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<bool> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to call Screen Saver SetActive: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(reply.value() ? i18n("Screen saver activated") : i18n("Screen saver state was not changed"));
    });
}
