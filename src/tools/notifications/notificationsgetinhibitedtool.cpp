/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "notificationsgetinhibitedtool.h"
#include "common/toolutils.h"
#include "notificationsdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusVariant>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

NotificationsGetInhibitedTool::NotificationsGetInhibitedTool() = default;
NotificationsGetInhibitedTool::~NotificationsGetInhibitedTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool NotificationsGetInhibitedTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"notifications_get_inhibited"_s,
        i18n("Notifications Get Do Not Disturb"),
        u"Return whether notifications are currently inhibited (\"Do not disturb\" mode)"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::Notifications);
    return tool;
}

void NotificationsGetInhibitedTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(NotificationsDBus::inhibited(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QDBusVariant> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to query notifications Inhibited: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(reply.value().variant().toBool() ? i18n("Do not disturb is enabled") : i18n("Do not disturb is disabled"));
    });
}
