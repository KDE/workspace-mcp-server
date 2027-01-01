/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "kwineffectslisttool.h"
#include "common/toolutils.h"
#include "kwineffectsdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QStringList>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

KWinEffectsListTool::KWinEffectsListTool() = default;
KWinEffectsListTool::~KWinEffectsListTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool KWinEffectsListTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"kwin_effects_list"_s,
        i18n("List KWin Effects"),
        u"Return the ids of the available KWin effects, and which ones are loaded and currently active"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::KWinEffects);
    return tool;
}

void KWinEffectsListTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(KWinEffectsDBus::fetchEffects(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QVariantMap> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to list KWin effects: %1", reply.error().message()), true);
            return;
        }
        const QVariantMap properties = reply.value();
        QStringList effects = properties.value(u"listOfEffects"_s).toStringList();
        const QStringList loaded = properties.value(u"loadedEffects"_s).toStringList();
        const QStringList active = properties.value(u"activeEffects"_s).toStringList();
        effects.sort();

        QStringList lines;
        lines.reserve(effects.count() + 1);
        lines.append(u"Effects: %1 (loaded: %2, active: %3)"_s.arg(effects.count()).arg(loaded.count()).arg(active.count()));
        for (const QString &effect : std::as_const(effects)) {
            QString line = u"- "_s + effect;
            if (loaded.contains(effect)) {
                line += u" (loaded)"_s;
            }
            if (active.contains(effect)) {
                line += u" (active)"_s;
            }
            lines.append(line);
        }
        call->finishWithText(lines.join(u'\n'));
    });
}
