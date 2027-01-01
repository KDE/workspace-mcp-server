/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "toolutils.h"
#include <KLocalizedString>
#include <QProcess>
#include <QProcessEnvironment>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolCommonUtils>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolTool>
using namespace Qt::Literals::StringLiterals;

QString ToolUtils::groupTitleFromType(TitleType type)
{
    switch (type) {
    case ScreenSaver:
        return i18n("ScreenSaver");
    case VirtualDesktop:
        return i18n("Virtual Desktop");
    case Activities:
        return i18n("Activities");
    case WindowManager:
        return i18n("Window Manager");
    case Plasma:
        return i18n("Plasma");
    case KWinEffects:
        return i18n("KWin Effects");
    case Notifications:
        return i18n("Notifications");
    case PowerManagement:
        return i18n("Power Management");
    }
    Q_UNREACHABLE();
    return {};
}

QString ToolUtils::groupFromType(TitleType type)
{
    switch (type) {
    case ScreenSaver:
        return u"screen_saver"_s;
    case VirtualDesktop:
        return u"virtual_desktop"_s;
    case Activities:
        return u"activities"_s;
    case WindowManager:
        return u"window_manager"_s;
    case Plasma:
        return u"plasma"_s;
    case KWinEffects:
        return u"kwin_effects"_s;
    case Notifications:
        return u"notifications"_s;
    case PowerManagement:
        return u"power_management"_s;
    }
    Q_UNREACHABLE();
    return {};
}

void ToolUtils::addToolMeta(TextAutoGenerateTextMcpProtocolCore::McpProtocolTool &tool, TitleType type)
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolCommonUtils::addToolMeta(tool, groupFromType(type), groupTitleFromType(type));
}

void ToolUtils::forceLanguage(QProcess *proc)
{
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    // Force untranslated output so it can be parsed
    env.insert(u"LANGUAGE"_s, u"C"_s);
    env.insert(u"LC_ALL"_s, u"C"_s);
    proc->setProcessEnvironment(env);
}
