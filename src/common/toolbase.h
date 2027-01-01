/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/
#pragma once

#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerConfirmationTool>

class ToolBase : public TextAutoGenerateTextMcpProtocolCore::McpProtocolServerConfirmationTool
{
public:
    ToolBase();
    ~ToolBase() override;

protected:
    [[nodiscard]] bool askModify() const override;
};
