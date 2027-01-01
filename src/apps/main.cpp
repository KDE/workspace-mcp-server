/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "config-kde-workspace-mcp.h"
#include "kdeworkspacemcp_debug.h"
#include "kdeworkspacemcpcommandlineparser.h"
#include "kdeworkspacemcpprotocolmanager.h"
#include <KAboutData>
#include <KCrash>
#include <KDBusService>
#include <KLocalizedString>
#include <QCommandLineParser>
#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QTimer>
#include <cstdio>
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 56)
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerCommandLineParser>
#elif TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 47)
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerUtils>
#endif

using namespace Qt::Literals::StringLiterals;

int main(int argc, char **argv)
{
    const QCoreApplication app(argc, argv);
    // KJob holds a QEventLoopLocker: don't quit when last job finishes
    QCoreApplication::setQuitLockEnabled(false);

    KAboutData aboutData(u"kdeworkspacemcp"_s,
                         i18n("KDE Workspace MCP Server"),
                         QStringLiteral(KDE_WORKSPACE_MCP_VERSION),
                         i18n("KDE Workspace MCP Server"),
                         KAboutLicense::GPL_V2,
                         i18n("Copyright © 2026-2027 Laurent Montel"));
    aboutData.addAuthor(i18nc("@info:credit", "Laurent Montel"), i18n("Maintainer"), u"montel@kde.org"_s);
    aboutData.setOrganizationDomain("kde.org"_ba);

    KAboutData::setApplicationData(aboutData);
    KCrash::initialize();

    QCommandLineParser parser;

#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 56)
    using TextAutoGenerateTextMcpProtocolCore::McpProtocolServerCommandLineParser;
    McpProtocolServerCommandLineParser::Options options = McpProtocolServerCommandLineParser::Option::Url | McpProtocolServerCommandLineParser::Option::Replace
        | McpProtocolServerCommandLineParser::Option::SelfTest;
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 58)
    options |= McpProtocolServerCommandLineParser::Option::NoStateless;
#endif
    const McpProtocolServerCommandLineParser commandLineParser(&parser, options);
#else
    KdeWorkspaceMcpCommandLineParser commandLineParser(&parser);
#endif
    aboutData.setupCommandLine(&parser);
    parser.process(app);
    aboutData.processCommandLine(&parser);
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 56)
    if (commandLineParser.toolsOptionRequested()) {
        const KdeWorkspaceMcpProtocolManager manager;
        commandLineParser.printRequestedTools(manager.tools());
        return 0;
    }
    const bool replace = commandLineParser.replace();
    const QString url = commandLineParser.url();
    const bool selfTest = commandLineParser.selfTest();
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 58)
    const bool stateless = !commandLineParser.noStateless();
#endif
#else
    if (parser.isSet(KdeWorkspaceMcpCommandLineParser::optionParserFromEnum(KdeWorkspaceMcpCommandLineParser::OptionParser::ListTools))) {
        const KdeWorkspaceMcpProtocolManager manager;
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 47)
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::printTools(manager.tools());
#else
        KdeWorkspaceMcpCommandLineParser::printTools(manager.tools());
#endif
        return 0;
    }
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 51)
    if (parser.isSet(KdeWorkspaceMcpCommandLineParser::optionParserFromEnum(KdeWorkspaceMcpCommandLineParser::OptionParser::ListToolsWithArguments))) {
        const KdeWorkspaceMcpProtocolManager manager;
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::printToolsWithArguments(manager.tools());
        return 0;
    }
#endif
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 55)
    if (const QString toolInfoOption = KdeWorkspaceMcpCommandLineParser::optionParserFromEnum(KdeWorkspaceMcpCommandLineParser::OptionParser::ToolInfo);
        parser.isSet(toolInfoOption)) {
        const KdeWorkspaceMcpProtocolManager manager;
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::printToolWithArguments(manager.tools(), parser.value(toolInfoOption));
        return 0;
    }
#endif
    const bool replace = parser.isSet(KdeWorkspaceMcpCommandLineParser::optionParserFromEnum(KdeWorkspaceMcpCommandLineParser::OptionParser::Replace));
    const QString url = parser.value(KdeWorkspaceMcpCommandLineParser::optionParserFromEnum(KdeWorkspaceMcpCommandLineParser::OptionParser::Url));
    const bool selfTest = parser.isSet(KdeWorkspaceMcpCommandLineParser::optionParserFromEnum(KdeWorkspaceMcpCommandLineParser::OptionParser::SelfTest));
#endif

    if (!replace && QDBusConnection::sessionBus().interface()->isServiceRegistered(u"org.kde.kdeworkspacemcp"_s)) {
        fprintf(stderr, "%s\n", qPrintable(i18n("KDE Workspace MCP Server is already running.")));
        return 1;
    }

    const KDBusService service(KDBusService::Unique | (replace ? KDBusService::Replace : KDBusService::StartupOptions{}));
    QObject::connect(&service, &KDBusService::activateRequested, &app, [](const QStringList &arguments, const QString &workingDirectory) {
        qCInfo(KDE_WORKSPACE_MCP_LOG) << "Another instance tried to start, arguments:" << arguments << "working directory:" << workingDirectory;
    });

    KdeWorkspaceMcpProtocolManager manager;
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 58)
    manager.setStatelessProtocolEnabled(stateless);
#endif
    if (!manager.start(url)) {
        return 0;
    }
    if (!QDBusConnection::sessionBus().registerObject(u"/"_s, &manager, QDBusConnection::ExportScriptableSlots)) {
        qCWarning(KDE_WORKSPACE_MCP_LOG) << "Impossible to register session bus";
        return 1;
    }
    if (selfTest) {
        QTimer::singleShot(std::chrono::milliseconds(250), &app, &QCoreApplication::quit);
    }

    return app.exec();
}
