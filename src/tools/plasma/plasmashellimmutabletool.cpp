/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "plasmashellimmutabletool.h"
#include "common/toolutils.h"
#include "plasmashelldbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

PlasmaShellImmutableTool::PlasmaShellImmutableTool() = default;
PlasmaShellImmutableTool::~PlasmaShellImmutableTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PlasmaShellImmutableTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"plasma_get_immutable"_s,
                                                                               i18n("Plasma Get Immutable"),
                                                                               u"Return whether the Plasma shell is currently immutable"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void PlasmaShellImmutableTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(PlasmaShellDBus::immutable(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<bool> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to query Plasma immutable: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(reply.value() ? i18n("Plasma is immutable") : i18n("Plasma is not immutable"));
    });
}
