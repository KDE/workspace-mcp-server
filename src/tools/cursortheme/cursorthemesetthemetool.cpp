/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "cursorthemesetthemetool.h"
#include "common/plasmaapplyprocess.h"
#include "common/toolutils.h"
#include <KLocalizedString>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

CursorThemeSetThemeTool::CursorThemeSetThemeTool() = default;
CursorThemeSetThemeTool::~CursorThemeSetThemeTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool CursorThemeSetThemeTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"plasma_cursor_theme_set"_s,
        i18n("Set Cursor Theme"),
        u"Apply a mouse cursor theme to the current Plasma session"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{{u"name"_s,
                                    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                                        u"string"_s,
                                        u"Id of the cursor theme, the value between brackets as listed by plasma_cursor_theme_list"_s)}},
        {u"name"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void CursorThemeSetThemeTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QJsonValue nameValue = call->arguments().value(u"name"_s);
    const QString name = nameValue.toString().trimmed();
    if (!nameValue.isString() || name.isEmpty()) {
        call->finishWithText(i18n("Argument name must be a non-empty string"), true);
        return;
    }
    // "--" so that a name starting with '-' is not parsed as an option
    PlasmaApplyProcess::run(call, u"plasma-apply-cursortheme"_s, {u"--"_s, name});
}
