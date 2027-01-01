/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/
#pragma once
#include "textautogeneratetextmcpprotocolcore_version.h"
#include <QString>
#include <cstdint>
class QCommandLineParser;
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION < QT_VERSION_CHECK(2, 3, 47)
#include <QList>
namespace TextAutoGenerateTextMcpProtocolCore
{
class McpProtocolTool;
}
#endif
class KdeWorkspaceMcpCommandLineParser
{
public:
    enum class OptionParser : uint8_t {
        ListTools = 0,
        Url,
        SelfTest,
        Replace,
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 51)
        ListToolsWithArguments,
#endif
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 55)
        ToolInfo,
#endif
    };

    explicit KdeWorkspaceMcpCommandLineParser(QCommandLineParser *parser);
    ~KdeWorkspaceMcpCommandLineParser();

    [[nodiscard]] static QString optionParserFromEnum(OptionParser e);
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION < QT_VERSION_CHECK(2, 3, 47)
    static void printTools(const QList<TextAutoGenerateTextMcpProtocolCore::McpProtocolTool> &lst);
#endif

private:
    void initializeCommandLine(QCommandLineParser *parser);
};
