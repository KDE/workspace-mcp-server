/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "powermanagementlidstatetool.h"
#include "common/toolutils.h"
#include "powermanagementdbus.h"
#include <KLocalizedString>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

PowerManagementLidStateTool::PowerManagementLidStateTool() = default;
PowerManagementLidStateTool::~PowerManagementLidStateTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PowerManagementLidStateTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"power_management_get_lid_state"_s,
                                                                               i18n("Get Lid State"),
                                                                               u"Return whether the computer has a lid (laptop) and whether it is closed"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::PowerManagement);
    return tool;
}

void PowerManagementLidStateTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QDBusPendingCall presentCall = PowerManagementDBus::isLidPresent();
    const QDBusPendingCall closedCall = PowerManagementDBus::isLidClosed();
    PowerManagementDBus::whenAllFinished({presentCall, closedCall}, call, [call, presentCall, closedCall]() {
        const QDBusPendingReply<bool> presentReply = presentCall;
        const QDBusPendingReply<bool> closedReply = closedCall;
        for (const QDBusError &error : {presentReply.error(), closedReply.error()}) {
            if (error.isValid()) {
                call->finishWithText(i18n("Unable to query lid state: %1", error.message()), true);
                return;
            }
        }
        if (!presentReply.value()) {
            call->finishWithText(i18n("No lid present"));
            return;
        }
        call->finishWithText(closedReply.value() ? i18n("Lid is closed") : i18n("Lid is open"));
    });
}
