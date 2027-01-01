/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/
#include "kdeworkspacemcpcommandlineparser.h"
#include <KLocalizedString>
#include <QCommandLineOption>
#include <QCommandLineParser>
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION < QT_VERSION_CHECK(2, 3, 47)
#include <QTextStream>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolTool>
#include <algorithm>
#endif
using namespace Qt::Literals::StringLiterals;

KdeWorkspaceMcpCommandLineParser::KdeWorkspaceMcpCommandLineParser(QCommandLineParser *parser)
{
    initializeCommandLine(parser);
}

KdeWorkspaceMcpCommandLineParser::~KdeWorkspaceMcpCommandLineParser() = default;

void KdeWorkspaceMcpCommandLineParser::initializeCommandLine(QCommandLineParser *parser)
{
    parser->addOption(
        QCommandLineOption(QStringList() << optionParserFromEnum(OptionParser::Url), i18nc("@info:shell", "Url where server listens."), u"url"_s));
    parser->addOption(
        QCommandLineOption(QStringList() << optionParserFromEnum(OptionParser::ListTools), i18nc("@info:shell", "List supported MCP tools and exit.")));
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 51)
    parser->addOption(QCommandLineOption(QStringList() << optionParserFromEnum(OptionParser::ListToolsWithArguments),
                                         i18nc("@info:shell", "List supported MCP tools with their arguments and exit.")));
#endif
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 55)
    parser->addOption(QCommandLineOption(QStringList() << optionParserFromEnum(OptionParser::ToolInfo),
                                         i18nc("@info:shell", "Show the description and arguments of the given MCP tool and exit."),
                                         u"tool"_s));
#endif

    QCommandLineOption selfTestOption(optionParserFromEnum(OptionParser::SelfTest), QStringLiteral("internal, for automated testing"));
    selfTestOption.setFlags(QCommandLineOption::HiddenFromHelp);
    parser->addOption(selfTestOption);
    parser->addOption(QCommandLineOption(QStringList() << optionParserFromEnum(OptionParser::Replace), i18nc("@info:shell", "Replace an existing instance.")));
}

QString KdeWorkspaceMcpCommandLineParser::optionParserFromEnum(OptionParser e)
{
    switch (e) {
    case OptionParser::ListTools:
        return u"list-tools"_s;
    case OptionParser::Url:
        return u"url"_s;
    case OptionParser::SelfTest:
        return u"self-test"_s;
    case OptionParser::Replace:
        return u"replace"_s;
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 51)
    case OptionParser::ListToolsWithArguments:
        return u"list-tools-with-arguments"_s;
#endif
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 55)
    case OptionParser::ToolInfo:
        return u"tool-info"_s;
#endif
    }
    return {};
}

#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION < QT_VERSION_CHECK(2, 3, 47)
void KdeWorkspaceMcpCommandLineParser::printTools(const QList<TextAutoGenerateTextMcpProtocolCore::McpProtocolTool> &lst)
{
    qsizetype nameWidth = 0;
    for (const auto &tool : lst) {
        nameWidth = std::max(nameWidth, tool.name().size());
    }
    QTextStream out(stdout);
    out << i18n("List of Tools:") << '\n';
    for (const auto &tool : lst) {
        out << "   " << tool.name().leftJustified(nameWidth) << "   " << tool.description().value_or(tool.title().value_or(QString())) << '\n';
    }
}
#endif
