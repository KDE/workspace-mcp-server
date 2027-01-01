/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "notificationsuninhibittool.h"
#include "common/toolutils.h"
#include "notificationsdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolArguments>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>
#include <limits>

using namespace Qt::Literals::StringLiterals;

NotificationsUnInhibitTool::NotificationsUnInhibitTool() = default;
NotificationsUnInhibitTool::~NotificationsUnInhibitTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool NotificationsUnInhibitTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"notifications_uninhibit"_s,
        i18n("Notifications Release Do Not Disturb"),
        u"Release a \"Do not disturb\" inhibition created by notifications_inhibit. "
        u"Notifications are shown again once no other inhibition remains"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{
            {u"cookie"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(u"integer"_s, u"Cookie returned by notifications_inhibit"_s)}},
        {u"cookie"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::Notifications);
    return tool;
}

void NotificationsUnInhibitTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const std::optional<qint64> cookie = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolArguments::integer(call->arguments().value(u"cookie"_s));
    if (!cookie || *cookie < 1 || *cookie > std::numeric_limits<uint>::max()) {
        call->finishWithText(i18n("Argument cookie must be a positive integer returned by notifications_inhibit"), true);
        return;
    }
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(NotificationsDBus::unInhibit(static_cast<uint>(*cookie)), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        if (watcher->isError()) {
            call->finishWithText(i18n("Unable to call notifications UnInhibit: %1", watcher->error().message()), true);
            return;
        }
        call->finishWithText(i18n("Do not disturb inhibition released"));
    });
}
