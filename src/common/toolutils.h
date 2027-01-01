/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include <QString>
#include <cstdint>

class QProcess;
namespace TextAutoGenerateTextMcpProtocolCore
{
class McpProtocolTool;
}
namespace ToolUtils
{
enum TitleType : uint8_t {
    ScreenSaver,
    VirtualDesktop,
    Activities,
    WindowManager,
    Plasma,
    KWinEffects,
    Notifications,
    PowerManagement,
};

void addToolMeta(TextAutoGenerateTextMcpProtocolCore::McpProtocolTool &tool, TitleType type);
[[nodiscard]] QString groupFromType(TitleType type);
[[nodiscard]] QString groupTitleFromType(TitleType type);
void forceLanguage(QProcess *proc);
}
