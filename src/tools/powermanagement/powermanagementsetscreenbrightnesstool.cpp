/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "powermanagementsetscreenbrightnesstool.h"
#include "common/toolutils.h"
#include "powermanagementdbus.h"
#include "screenbrightnessdbus.h"
#include <KLocalizedString>
#include <QDBusPendingReply>
#include <QJsonValue>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolArguments>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;
namespace
{
void applyBrightness(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call,
                     const QList<ScreenBrightnessDBus::Display> &displays,
                     const QString &requestedDisplay,
                     int percent)
{
    QList<ScreenBrightnessDBus::Display> targets;
    if (requestedDisplay.isEmpty()) {
        targets = displays;
    } else {
        for (const ScreenBrightnessDBus::Display &display : displays) {
            if (display.name == requestedDisplay || display.label.compare(requestedDisplay, Qt::CaseInsensitive) == 0) {
                targets.append(display);
                break;
            }
        }
        if (targets.isEmpty()) {
            call->finishWithText(i18n("Display \"%1\" not found or does not support brightness control", requestedDisplay), true);
            return;
        }
    }
    if (targets.isEmpty()) {
        call->finishWithText(i18n("No display supports brightness control"), true);
        return;
    }

    QList<QDBusPendingCall> calls;
    QStringList names;
    calls.reserve(targets.size());
    names.reserve(targets.size());
    for (const ScreenBrightnessDBus::Display &display : std::as_const(targets)) {
        calls.append(ScreenBrightnessDBus::setBrightness(display.name, ScreenBrightnessDBus::brightnessFromPercent(display, percent)));
        names.append(display.label.isEmpty() ? display.name : display.label);
    }
    PowerManagementDBus::whenAllFinished(calls, call, [call, calls, names, percent]() {
        for (const QDBusPendingCall &pendingCall : calls) {
            if (pendingCall.isError()) {
                call->finishWithText(i18n("Unable to set screen brightness: %1", pendingCall.error().message()), true);
                return;
            }
        }
        call->finishWithText(i18n("Brightness of %1 set to %2%", names.join(u", "_s), percent));
    });
}
}

PowerManagementSetScreenBrightnessTool::PowerManagementSetScreenBrightnessTool() = default;
PowerManagementSetScreenBrightnessTool::~PowerManagementSetScreenBrightnessTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool PowerManagementSetScreenBrightnessTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"power_management_set_screen_brightness"_s,
        i18n("Set Screen Brightness"),
        u"Set the brightness of a display, or of all displays which support brightness control. 0 is the lowest brightness that keeps the display on"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{
            {u"brightness"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(u"integer"_s, u"Brightness in percent, from 0 to 100"_s)},
            {u"display"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                 u"string"_s,
                 u"Id (e.g. display0) or label of the display, as listed by power_management_get_screen_brightness. Defaults to all displays"_s)}},
        {u"brightness"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::PowerManagement);
    return tool;
}

void PowerManagementSetScreenBrightnessTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QMap<QString, QJsonValue> arguments = call->arguments();
    const std::optional<qint64> brightness = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolArguments::integer(arguments.value(u"brightness"_s));
    if (!brightness || *brightness < 0 || *brightness > 100) {
        call->finishWithText(i18n("Argument brightness must be an integer between 0 and 100"), true);
        return;
    }
    const QJsonValue displayValue = arguments.value(u"display"_s);
    if (!displayValue.isUndefined() && !displayValue.isNull() && !displayValue.isString()) {
        call->finishWithText(i18n("Argument display must be a string"), true);
        return;
    }
    const QString display = displayValue.toString().trimmed();
    const int percent = static_cast<int>(*brightness);

    ScreenBrightnessDBus::fetchDisplays(call, [call, display, percent](const QList<ScreenBrightnessDBus::Display> &displays, const QString &error) {
        if (!error.isEmpty()) {
            call->finishWithText(i18n("Unable to query screen brightness: %1", error), true);
            return;
        }
        applyBrightness(call, displays, display, percent);
    });
}
