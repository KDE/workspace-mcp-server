/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "notificationsinhibittool.h"
#include "common/toolutils.h"
#include "notificationsdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

namespace
{
constexpr int maximumReasonLength = 200;
}

NotificationsInhibitTool::NotificationsInhibitTool() = default;
NotificationsInhibitTool::~NotificationsInhibitTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool NotificationsInhibitTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"notifications_inhibit"_s,
        i18n("Notifications Enable Do Not Disturb"),
        u"Enable \"Do not disturb\" mode by inhibiting notifications, and return a cookie to pass to notifications_uninhibit. "
        u"The inhibition ends when it is released or when this MCP server exits"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{{u"reason"_s,
                                    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                                        u"string"_s,
                                        u"Reason shown to the user, at most %1 characters; optional"_s.arg(maximumReasonLength))}},
        {});
    ToolUtils::addToolMeta(tool, ToolUtils::Notifications);
    return tool;
}

void NotificationsInhibitTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    QString reason;
    if (const QJsonValue reasonValue = call->arguments().value(u"reason"_s); !reasonValue.isUndefined() && !reasonValue.isNull()) {
        reason = reasonValue.toString().simplified();
        if (!reasonValue.isString() || reason.size() > maximumReasonLength) {
            call->finishWithText(i18n("Argument reason must be a string of at most %1 characters", maximumReasonLength), true);
            return;
        }
    }
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(NotificationsDBus::inhibit(reason), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<uint> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to call notifications Inhibit: %1", reply.error().message()), true);
            return;
        }
        call->finishWithText(i18n("Do not disturb enabled, cookie: %1", reply.value()));
    });
}
