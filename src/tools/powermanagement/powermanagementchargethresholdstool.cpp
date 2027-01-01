/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "powermanagementchargethresholdstool.h"
#include "common/toolutils.h"
#include "powermanagementdbus.h"
#include <KLocalizedString>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

PowerManagementChargeThresholdsTool::PowerManagementChargeThresholdsTool() = default;
PowerManagementChargeThresholdsTool::~PowerManagementChargeThresholdsTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PowerManagementChargeThresholdsTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"power_management_get_charge_thresholds"_s,
        i18n("Get Battery Charge Thresholds"),
        u"Return the battery charge start and stop thresholds (in percent) and whether battery conservation mode is enabled"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::PowerManagement);
    return tool;
}

void PowerManagementChargeThresholdsTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QDBusPendingCall startCall = PowerManagementDBus::chargeStartThreshold();
    const QDBusPendingCall stopCall = PowerManagementDBus::chargeStopThreshold();
    const QDBusPendingCall conservationCall = PowerManagementDBus::isBatteryConservationModeEnabled();
    PowerManagementDBus::whenAllFinished({startCall, stopCall, conservationCall}, call, [call, startCall, stopCall, conservationCall]() {
        const QDBusPendingReply<int> startReply = startCall;
        const QDBusPendingReply<int> stopReply = stopCall;
        const QDBusPendingReply<bool> conservationReply = conservationCall;
        for (const QDBusError &error : {startReply.error(), stopReply.error(), conservationReply.error()}) {
            if (error.isValid()) {
                call->finishWithText(i18n("Unable to query battery charge thresholds: %1", error.message()), true);
                return;
            }
        }
        // 0 and 100 are the defaults: no threshold is set
        const QStringList lines{
            i18n("Charge start threshold: %1%", startReply.value()),
            i18n("Charge stop threshold: %1%", stopReply.value()),
            conservationReply.value() ? i18n("Battery conservation mode: enabled") : i18n("Battery conservation mode: disabled"),
        };
        call->finishWithText(lines.join(u'\n'));
    });
}
