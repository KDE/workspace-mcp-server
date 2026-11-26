/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "kdeworkspacemcpcommandlineparser.h"
#include "kdeworkspacemcpprotocolmanager.h"
#include <KAboutData>
#include <KCrash>
#include <KDBusService>
#include <KLocalizedString>
#include <QCommandLineParser>
#include <QCoreApplication>
#include <QDBusConnection>
#include <QTimer>
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 47)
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
                         i18n("Copyright © 2026 Laurent Montel"));
    aboutData.addAuthor(i18nc("@info:credit", "Laurent Montel"), i18n("Maintainer"), u"montel@kde.org"_s);
    aboutData.setOrganizationDomain("kde.org"_ba);

    KAboutData::setApplicationData(aboutData);
    KCrash::initialize();

    QCommandLineParser parser;

    KdeWorkspaceMcpCommandLineParser commandLineParser(&parser);
    aboutData.setupCommandLine(&parser);
    parser.process(app);
    aboutData.processCommandLine(&parser);
    if (parser.isSet(KdeWorkspaceMcpCommandLineParser::optionParserFromEnum(KdeWorkspaceMcpCommandLineParser::OptionParser::ListTools))) {
        const KdeWorkspaceMcpProtocolManager manager;
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 47)
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::printTools(manager.tools());
#else
        KdeWorkspaceMcpCommandLineParser::printTools(manager.tools());
#endif
        return 0;
    }

    const KDBusService service(KDBusService::Unique);

    KdeWorkspaceMcpProtocolManager manager;
    if (!manager.start(parser.value(KdeWorkspaceMcpCommandLineParser::optionParserFromEnum(KdeWorkspaceMcpCommandLineParser::OptionParser::Url)))) {
        return 0;
    }
    QDBusConnection::sessionBus().registerObject(u"/"_s, &manager, QDBusConnection::ExportScriptableSlots);
    if (parser.isSet(KdeWorkspaceMcpCommandLineParser::optionParserFromEnum(KdeWorkspaceMcpCommandLineParser::OptionParser::SelfTest))) {
        QTimer::singleShot(std::chrono::milliseconds(250), &app, &QCoreApplication::quit);
    }

    return app.exec();
}
