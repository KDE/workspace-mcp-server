/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "colorschemegetthemestool.h"
#include "common/toolutils.h"
#include <KLocalizedString>
#include <QProcess>
#include <QStandardPaths>
#include <QStringTokenizer>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

ColorSchemeGetThemesTool::ColorSchemeGetThemesTool() = default;
ColorSchemeGetThemesTool::~ColorSchemeGetThemesTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool ColorSchemeGetThemesTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"color_scheme_list"_s,
                                                                               i18n("List Color Schemes"),
                                                                               u"Return the installed Plasma color schemes and the current one"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::Plasma);
    return tool;
}

void ColorSchemeGetThemesTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QString program = QStandardPaths::findExecutable(u"plasma-apply-colorscheme"_s);
    if (program.isEmpty()) {
        call->finishWithText(i18n("Unable to find the \"plasma-apply-colorscheme\" program"), true);
        return;
    }

    // call is the parent: the process is deleted if the client cancels the request
    auto process = new QProcess(call);
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    // Force untranslated output so it can be parsed
    env.insert(u"LANGUAGE"_s, u"C"_s);
    env.insert(u"LC_ALL"_s, u"C"_s);
    process->setProcessEnvironment(env);

    QObject::connect(process, &QProcess::errorOccurred, call, [call, process](QProcess::ProcessError error) {
        if (error != QProcess::FailedToStart) {
            return;
        }
        process->deleteLater();
        call->finishWithText(i18n("Unable to start \"plasma-apply-colorscheme\": %1", process->errorString()), true);
    });
    QObject::connect(process, &QProcess::finished, call, [call, process](int exitCode, QProcess::ExitStatus exitStatus) {
        process->deleteLater();
        if (exitStatus != QProcess::NormalExit || exitCode != 0) {
            const QString errorOutput = QString::fromLocal8Bit(process->readAllStandardError()).trimmed();
            call->finishWithText(i18n("Unable to list color schemes: %1", errorOutput.isEmpty() ? process->errorString() : errorOutput), true);
            return;
        }
        static const QString currentMarker = u" (current color scheme)"_s;
        const QString output = QString::fromLocal8Bit(process->readAllStandardOutput());
        QStringList schemes;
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
            schemes.append(name);
        }
        QStringList lines;
        lines.reserve(schemes.count() + 1);
        lines.append(u"Color schemes: %1"_s.arg(schemes.count()));
        for (const QString &scheme : std::as_const(schemes)) {
            lines.append(scheme == current ? u"- %1 (current)"_s.arg(scheme) : u"- %1"_s.arg(scheme));
        }
        call->finishWithText(lines.join(u'\n'));
    });
    process->start(program, {u"--list-schemes"_s});
}
