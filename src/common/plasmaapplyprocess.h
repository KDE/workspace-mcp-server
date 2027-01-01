/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include <QString>
#include <QStringList>

namespace TextAutoGenerateTextMcpProtocolCore
{
class McpProtocolServerToolCall;
}

namespace PlasmaApplyProcess
{
/*!
 * Runs \a program (a plasma-apply-* tool) with \a arguments and untranslated output.
 * The call is finished with the program output, or with an error if the program
 * cannot be found, cannot be started or exits with a non-zero code.
 */
void run(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call, const QString &program, const QStringList &arguments);
}
