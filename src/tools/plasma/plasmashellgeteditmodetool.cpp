/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "plasmashellgeteditmodetool.h"
#include "common/toolutils.h"
#include "plasmashelldbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusVariant>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

PlasmaShellGetEditModeTool::PlasmaShellGetEditModeTool() = default;
PlasmaShellGetEditModeTool::~PlasmaShellGetEditModeTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PlasmaShellGetEditModeTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"plasma_get_edit_mode"_s,
                                                                               i18n("Plasma Get Edit Mode"),
                                                                               u"Return whether the Plasma shell is currently in edit mode"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void PlasmaShellGetEditModeTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(PlasmaShellDBus::editMode(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QDBusVariant> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to query Plasma edit mode: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(reply.value().variant().toBool() ? i18n("Edit mode is enabled") : i18n("Edit mode is disabled"));
    });
}
