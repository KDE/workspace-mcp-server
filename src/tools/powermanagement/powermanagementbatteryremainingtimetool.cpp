/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "powermanagementbatteryremainingtimetool.h"
#include "common/toolutils.h"
#include "powermanagementdbus.h"
#include <KFormat>
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

PowerManagementBatteryRemainingTimeTool::PowerManagementBatteryRemainingTimeTool() = default;
PowerManagementBatteryRemainingTimeTool::~PowerManagementBatteryRemainingTimeTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PowerManagementBatteryRemainingTimeTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"power_management_get_battery_remaining_time"_s,
        i18n("Get Battery Remaining Time"),
        u"Return the estimated time left before the battery is empty. There is no estimate when running on AC power or without a battery"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::PowerManagement);
    return tool;
}

void PowerManagementBatteryRemainingTimeTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(PowerManagementDBus::smoothedBatteryRemainingTime(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<qulonglong> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to call power management smoothedBatteryRemainingTime: %1", reply.error().message()), true);
            return;
        }
        // Milliseconds, 0 when discharging time is unknown
        const qulonglong remainingTime = reply.value();
        if (remainingTime == 0) {
            call->finishWithText(i18n("No battery remaining time estimate (running on AC power, battery charging or no battery)"));
            return;
        }
        call->finishWithText(i18n("Battery remaining time: %1 (%2 seconds)", KFormat().formatSpelloutDuration(remainingTime), remainingTime / 1000));
    });
}
