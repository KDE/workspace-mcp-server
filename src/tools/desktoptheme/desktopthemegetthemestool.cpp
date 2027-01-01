/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "desktopthemegetthemestool.h"
#include "common/toolutils.h"
#include <KLocalizedString>
#include <QProcess>
#include <QStandardPaths>
#include <QStringTokenizer>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

DesktopThemeGetThemesTool::DesktopThemeGetThemesTool() = default;
DesktopThemeGetThemesTool::~DesktopThemeGetThemesTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool DesktopThemeGetThemesTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"plasma_desktop_theme_list"_s,
                                                                               i18n("List Desktop Themes"),
                                                                               u"Return the installed Plasma desktop themes and the current one"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void DesktopThemeGetThemesTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QString program = QStandardPaths::findExecutable(u"plasma-apply-desktoptheme"_s);
    if (program.isEmpty()) {
        call->finishWithText(i18n("Unable to find the \"plasma-apply-desktoptheme\" program"), true);
        return;
    }

    // call is the parent: the process is deleted if the client cancels the request
    auto process = new QProcess(call);
    ToolUtils::forceLanguage(process);

    QObject::connect(process, &QProcess::errorOccurred, call, [call, process](QProcess::ProcessError error) {
        if (error != QProcess::FailedToStart) {
            return;
        }
        process->deleteLater();
        call->finishWithText(i18n("Unable to start \"plasma-apply-desktoptheme\": %1", process->errorString()), true);
    });
    QObject::connect(process, &QProcess::finished, call, [call, process](int exitCode, QProcess::ExitStatus exitStatus) {
        process->deleteLater();
        if (exitStatus != QProcess::NormalExit || exitCode != 0) {
            const QString errorOutput = QString::fromLocal8Bit(process->readAllStandardError()).trimmed();
            call->finishWithText(i18n("Unable to list desktop themes: %1", errorOutput.isEmpty() ? process->errorString() : errorOutput), true);
            return;
        }
        static const QString currentMarker = u" (current theme for this Plasma session)"_s;
        const QString output = QString::fromLocal8Bit(process->readAllStandardOutput());
        QStringList themes;
        QString current;
        for (const QStringView line : QStringTokenizer(output, u'\n', Qt::SkipEmptyParts)) {
            const QStringView trimmed = line.trimmed();
            if (!trimmed.startsWith(u"* "_s)) {
                continue;
            }
            QString name = trimmed.mid(2).toString();
            if (name.endsWith(currentMarker)) {
                name.chop(currentMarker.size());
                current = name;
            }
            themes.append(name);
        }
        QStringList lines;
        lines.reserve(themes.count() + 1);
        lines.append(u"Desktop themes: %1"_s.arg(themes.count()));
        for (const QString &theme : std::as_const(themes)) {
            lines.append(theme == current ? u"- %1 (current)"_s.arg(theme) : u"- %1"_s.arg(theme));
        }
        call->finishWithText(lines.join(u'\n'));
    });
    process->start(program, {u"--list-themes"_s});
}
