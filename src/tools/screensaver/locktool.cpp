/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "locktool.h"
#include "common/toolutils.h"
#include "screensaverdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

LockTool::LockTool() = default;
LockTool::~LockTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool LockTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"screen_saver_lock_screen"_s,
                                                                               i18n("Lock Screen"),
                                                                               u"Lock the screen of the current session"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify);
    ToolUtils::addToolMeta(tool, ToolUtils::ScreenSaver);
    return tool;
}

void LockTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(ScreenSaverDBus::lock(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        if (watcher->isError()) {
            call->finishWithText(i18n("Unable to lock the screen: %1", watcher->error().message()), true);
            return;
        }
        call->finishWithText(i18n("Screen locked"));
    });
}
