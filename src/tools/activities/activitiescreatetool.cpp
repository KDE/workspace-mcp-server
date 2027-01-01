/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "activitiescreatetool.h"
#include "activitiesdbus.h"
#include "common/toolutils.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

ActivitiesCreateTool::ActivitiesCreateTool() = default;
ActivitiesCreateTool::~ActivitiesCreateTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool ActivitiesCreateTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"activities_create"_s,
        i18n("Create Activity"),
        u"Create a new activity and return its id. The current activity is not changed"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{{u"name"_s,
                                    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                                        u"string"_s,
                                        u"Name of the new activity, not empty, at most %1 characters"_s.arg(ActivitiesDBus::maximumNameLength))}},
        {u"name"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::Activities);
    return tool;
}

void ActivitiesCreateTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QJsonValue nameValue = call->arguments().value(u"name"_s);
    const QString name = nameValue.toString().simplified();
    if (!nameValue.isString() || name.isEmpty() || name.size() > ActivitiesDBus::maximumNameLength) {
        call->finishWithText(i18n("Argument name must be a non-empty string of at most %1 characters", ActivitiesDBus::maximumNameLength), true);
        return;
    }

    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(ActivitiesDBus::addActivity(name), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, name](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QString> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to create activity: %1", reply.error().message()), true);
            return;
        }
        if (reply.value().isEmpty()) {
            call->finishWithText(i18n("Activity \"%1\" could not be created", name), true);
            return;
        }
        call->finishWithText(i18n("Activity \"%1\" created (id: %2)", name, reply.value()));
    });
}
