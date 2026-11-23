/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "setvirtualdesktopnametool.h"
#include "common/toolutils.h"
#include "virtualdesktopdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolArguments>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>
#include <algorithm>

using namespace Qt::Literals::StringLiterals;
namespace
{
// Desktop names are shown in pager and overview: keep them short
constexpr qsizetype maximumNameLength = 100;

void renameDesktop(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call,
                   const VirtualDesktopDBus::State &state,
                   int desktop,
                   const QString &name)
{
    // desktop is 1-based, KWin positions are 0-based
    const auto it = std::ranges::find(state.desktops, desktop - 1, &VirtualDesktopDBus::DesktopData::position);
    if (it == state.desktops.cend()) {
        call->finishWithText(i18np("Invalid desktop %2: there is only %1 virtual desktop",
                                   "Invalid desktop %2: there are only %1 virtual desktops",
                                   state.desktops.count(),
                                   desktop),
                             true);
        return;
    }
    if (it->name == name) {
        call->finishWithText(i18n("Virtual desktop %1 is already named \"%2\"", desktop, name));
        return;
    }

    auto watcher = new QDBusPendingCallWatcher(VirtualDesktopDBus::setDesktopName(it->id, name), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, desktop, name](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        if (watcher->isError()) {
            call->finishWithText(i18n("Unable to rename virtual desktop: %1", watcher->error().message()), true);
            return;
        }
        call->finishWithText(i18n("Virtual desktop %1 renamed to \"%2\"", desktop, name));
    });
}
}

SetVirtualDesktopNameTool::SetVirtualDesktopNameTool() = default;
SetVirtualDesktopNameTool::~SetVirtualDesktopNameTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool SetVirtualDesktopNameTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"virtual_desktop_set_name"_s,
        i18n("Set Virtual Desktop Name"),
        u"Rename a virtual desktop"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{{u"desktop"_s,
                                    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                                        u"integer"_s,
                                        u"Number of the virtual desktop to rename, starting at 1 (as listed by virtual_desktop_count)"_s)},
                                   {u"name"_s,
                                    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                                        u"string"_s,
                                        u"New name of the virtual desktop, not empty, at most %1 characters"_s.arg(maximumNameLength))}},
        {u"desktop"_s, u"name"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::VirtualDesktop);
    return tool;
}

void SetVirtualDesktopNameTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const QMap<QString, QJsonValue> arguments = call->arguments();
    const std::optional<qint64> desktopValue = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolArguments::integer(arguments.value(u"desktop"_s));
    if (!desktopValue || *desktopValue < 1 || *desktopValue > VirtualDesktopDBus::maximumCount) {
        call->finishWithText(i18n("Argument desktop must be an integer between 1 and %1", VirtualDesktopDBus::maximumCount), true);
        return;
    }
    const int desktop = static_cast<int>(*desktopValue);

    const QJsonValue nameValue = arguments.value(u"name"_s);
    const QString name = nameValue.toString().simplified();
    if (!nameValue.isString() || name.isEmpty() || name.size() > maximumNameLength) {
        call->finishWithText(i18n("Argument name must be a non-empty string of at most %1 characters", maximumNameLength), true);
        return;
    }

    // Desktop ids are needed to rename a desktop
    auto watcher = new QDBusPendingCallWatcher(VirtualDesktopDBus::fetchState(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, desktop, name](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QVariantMap> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to query KWin virtual desktops: %1", reply.error().message()), true);
            return;
        }
        renameDesktop(call, VirtualDesktopDBus::stateFromProperties(reply.value()), desktop, name);
    });
}
