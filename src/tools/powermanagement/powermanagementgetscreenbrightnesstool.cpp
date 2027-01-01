/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "powermanagementgetscreenbrightnesstool.h"
#include "common/toolutils.h"
#include "screenbrightnessdbus.h"
#include <KLocalizedString>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

PowerManagementGetScreenBrightnessTool::PowerManagementGetScreenBrightnessTool() = default;
PowerManagementGetScreenBrightnessTool::~PowerManagementGetScreenBrightnessTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PowerManagementGetScreenBrightnessTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"power_management_get_screen_brightness"_s,
        i18n("Get Screen Brightness"),
        u"Return the displays which support brightness control with their id, label, whether they are built-in and their brightness in percent"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::PowerManagement);
    return tool;
}

void PowerManagementGetScreenBrightnessTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    ScreenBrightnessDBus::fetchDisplays(call, [call](const QList<ScreenBrightnessDBus::Display> &displays, const QString &error) {
        if (!error.isEmpty()) {
            call->finishWithText(i18n("Unable to query screen brightness: %1", error), true);
            return;
        }
        if (displays.isEmpty()) {
            call->finishWithText(i18n("No display supports brightness control"));
            return;
        }
        QStringList lines;
        lines.reserve(displays.size());
        for (const ScreenBrightnessDBus::Display &display : displays) {
            lines.append(display.internal ? i18n("%1: %2 (built-in), brightness %3%", display.name, display.label, ScreenBrightnessDBus::percent(display))
                                          : i18n("%1: %2 (external), brightness %3%", display.name, display.label, ScreenBrightnessDBus::percent(display)));
        }
        call->finishWithText(lines.join(u'\n'));
    });
}
