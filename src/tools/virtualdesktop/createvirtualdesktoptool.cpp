/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "createvirtualdesktoptool.h"
#include "common/toolutils.h"
#include "virtualdesktopdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolArguments>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;
namespace
{
void createDesktop(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call,
                   const VirtualDesktopDBus::State &state,
                   std::optional<int> position,
                   const QString &name)
{
    const int count = static_cast<int>(state.desktops.count());
    if (count >= VirtualDesktopDBus::maximumCount) {
        call->finishWithText(i18n("Unable to create a virtual desktop: the maximum of %1 virtual desktops is reached", VirtualDesktopDBus::maximumCount), true);
        return;
    }
    // position is 1-based, KWin positions are 0-based; default is after the last desktop
    const int desktop = position.value_or(count + 1);
    if (desktop > count + 1) {
        call->finishWithText(i18n("Invalid position %1: it must be between 1 and %2", desktop, count + 1), true);
        return;
    }
    const QString desktopName = name.isEmpty() ? i18n("Desktop %1", desktop) : name;

    auto watcher = new QDBusPendingCallWatcher(VirtualDesktopDBus::createDesktop(desktop - 1, desktopName), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, desktop, desktopName](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        if (watcher->isError()) {
            call->finishWithText(i18n("Unable to create virtual desktop: %1", watcher->error().message()), true);
            return;
        }
        call->finishWithText(i18n("Virtual desktop \"%1\" created at position %2", desktopName, desktop));
    });
}
}

CreateVirtualDesktopTool::CreateVirtualDesktopTool() = default;
CreateVirtualDesktopTool::~CreateVirtualDesktopTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool CreateVirtualDesktopTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"virtual_desktop_create"_s,
        i18n("Create Virtual Desktop"),
        u"Create a new virtual desktop"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{
            {u"name"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                 u"string"_s,
                 u"Name of the new virtual desktop, at most %1 characters; a default name is used when omitted"_s.arg(VirtualDesktopDBus::maximumNameLength))},
            {u"position"_s,
             TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                 u"integer"_s,
                 u"Position of the new virtual desktop, starting at 1; following desktops are shifted. Defaults to after the last desktop"_s)}},
        {});
    ToolUtils::addToolMeta(tool, ToolUtils::VirtualDesktop);
    return tool;
}

void CreateVirtualDesktopTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QMap<QString, QJsonValue> arguments = call->arguments();

    QString name;
    if (const QJsonValue nameValue = arguments.value(u"name"_s); !nameValue.isUndefined() && !nameValue.isNull()) {
        name = nameValue.toString().simplified();
        if (!nameValue.isString() || name.size() > VirtualDesktopDBus::maximumNameLength) {
            call->finishWithText(i18n("Argument name must be a string of at most %1 characters", VirtualDesktopDBus::maximumNameLength), true);
            return;
        }
    }

    std::optional<int> position;
    if (const QJsonValue positionValue = arguments.value(u"position"_s); !positionValue.isUndefined() && !positionValue.isNull()) {
        const std::optional<qint64> value = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolArguments::integer(positionValue);
        if (!value || *value < 1 || *value > VirtualDesktopDBus::maximumCount) {
            call->finishWithText(i18n("Argument position must be an integer between 1 and %1", VirtualDesktopDBus::maximumCount), true);
            return;
        }
        position = static_cast<int>(*value);
    }

    // The current number of desktops is needed to validate the position
    auto watcher = new QDBusPendingCallWatcher(VirtualDesktopDBus::fetchState(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, position, name](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QVariantMap> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to query KWin virtual desktops: %1", reply.error().message()), true);
            return;
        }
        createDesktop(call, VirtualDesktopDBus::stateFromProperties(reply.value()), position, name);
    });
}
