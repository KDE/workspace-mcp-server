/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/
#include "toolbase.h"
#include <KConfigGroup>
#include <KSharedConfig>

using namespace Qt::Literals::StringLiterals;

ToolBase::ToolBase() = default;

ToolBase::~ToolBase() = default;

bool ToolBase::askModify() const
{
    const KConfigGroup group(KSharedConfig::openConfig(u"kdeworkspacemcprc"_s), u"General"_s);
    return group.readEntry("AskModify", true);
}
