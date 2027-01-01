/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "screensavergetactivetool.h"
#include "common/toolutils.h"
#include "screensaverdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

ScreenSaverGetActiveTool::ScreenSaverGetActiveTool() = default;
ScreenSaverGetActiveTool::~ScreenSaverGetActiveTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool ScreenSaverGetActiveTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"screen_saver_get_active"_s,
                                                                               i18n("Screen Saver Get Active"),
                                                                               u"Return whether the screen saver is currently active"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::ScreenSaver);
    return tool;
}

void ScreenSaverGetActiveTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(ScreenSaverDBus::getActive(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<bool> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to query Screen Saver GetActive: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(reply.value() ? i18n("Screen saver is active") : i18n("Screen saver is inactive"));
    });
}
