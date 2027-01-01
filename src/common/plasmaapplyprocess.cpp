/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "plasmaapplyprocess.h"
#include "toolutils.h"
#include <KLocalizedString>
#include <QProcess>
#include <QStandardPaths>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

void PlasmaApplyProcess::run(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call, const QString &program, const QStringList &arguments)
{
    const QString executable = QStandardPaths::findExecutable(program);
    if (executable.isEmpty()) {
        call->finishWithText(i18n("Unable to find the \"%1\" program", program), true);
        return;
    }

    // call is the parent: the process is deleted if the client cancels the request
    auto process = new QProcess(call);
    ToolUtils::forceLanguage(process);

    QObject::connect(process, &QProcess::errorOccurred, call, [call, process, program](QProcess::ProcessError error) {
        if (error != QProcess::FailedToStart) {
            return;
        }
        process->deleteLater();
        call->finishWithText(i18n("Unable to start \"%1\": %2", program, process->errorString()), true);
    });
    QObject::connect(process, &QProcess::finished, call, [call, process, program](int exitCode, QProcess::ExitStatus exitStatus) {
        process->deleteLater();
        // plasma-apply-* tools print their error messages on stdout
        const QString output = QString::fromLocal8Bit(process->readAllStandardOutput() + process->readAllStandardError()).trimmed();
        if (exitStatus != QProcess::NormalExit || exitCode != 0) {
            call->finishWithText(i18n("\"%1\" failed: %2", program, output.isEmpty() ? process->errorString() : output), true);
            return;
        }
        call->finishWithText(output);
    });
    process->start(executable, arguments);
}
