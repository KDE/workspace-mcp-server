/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "kwineffectsloadtool.h"
#include "common/toolutils.h"
#include "kwineffectsdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QJsonValue>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

KWinEffectsLoadTool::KWinEffectsLoadTool() = default;
KWinEffectsLoadTool::~KWinEffectsLoadTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool KWinEffectsLoadTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"kwin_effects_load"_s,
        i18n("Load KWin Effect"),
        u"Load and enable a KWin effect for the current session (the KWin configuration is not changed)"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{{u"effect"_s,
                                    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                                        u"string"_s,
                                        u"Id of the effect (e.g. zoom, wobblywindows), as listed by kwin_effects_list"_s)}},
        {u"effect"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::KWinEffects);
    return tool;
}

void KWinEffectsLoadTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const std::optional<QString> effect = KWinEffectsDBus::effectFromArgument(call->arguments().value(u"effect"_s));
    if (!effect) {
        call->finishWithText(i18n("Argument effect must be a non-empty string of at most %1 characters", KWinEffectsDBus::maximumNameLength), true);
        return;
    }

    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(KWinEffectsDBus::loadEffect(*effect), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, effect = *effect](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<bool> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to load KWin effect \"%1\": %2", effect, reply.error().message()), true);
            return;
        }
        if (!reply.value()) {
            call->finishWithText(i18n("KWin effect \"%1\" could not be loaded (unknown, unsupported or already loaded)", effect), true);
            return;
        }
        call->finishWithText(i18n("KWin effect \"%1\" loaded", effect));
    });
}
