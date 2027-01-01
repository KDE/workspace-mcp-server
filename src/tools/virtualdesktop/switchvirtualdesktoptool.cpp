/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "switchvirtualdesktoptool.h"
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
void switchToDesktop(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call, const VirtualDesktopDBus::State &state, int desktop)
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
    const VirtualDesktopDBus::DesktopData data = *it;
    if (data.id == state.current) {
        call->finishWithText(i18n("Virtual desktop %1 (%2) is already the current one", desktop, data.name));
        return;
    }

    auto watcher = new QDBusPendingCallWatcher(VirtualDesktopDBus::setCurrentDesktop(data.id), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, desktop, name = data.name](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        if (watcher->isError()) {
            call->finishWithText(i18n("Unable to switch virtual desktop: %1", watcher->error().message()), true);
            return;
        }
        call->finishWithText(i18n("Switched to virtual desktop %1 (%2)", desktop, name));
    });
}
}

SwitchVirtualDesktopTool::SwitchVirtualDesktopTool() = default;
SwitchVirtualDesktopTool::~SwitchVirtualDesktopTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool SwitchVirtualDesktopTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"virtual_desktop_switch"_s,
        i18n("Switch Virtual Desktop"),
        u"Make the given virtual desktop the current one"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Modify,
        QMap<QString, QJsonObject>{{u"desktop"_s,
                                    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                                        u"integer"_s,
                                        u"Number of the virtual desktop to switch to, starting at 1 (as listed by virtual_desktop_get_count)"_s)}},
        {u"desktop"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::VirtualDesktop);
    return tool;
}

void SwitchVirtualDesktopTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const std::optional<qint64> desktopValue =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolArguments::integer(call->arguments().value(u"desktop"_s));
    if (!desktopValue || *desktopValue < 1 || *desktopValue > VirtualDesktopDBus::maximumCount) {
        call->finishWithText(i18n("Argument desktop must be an integer between 1 and %1", VirtualDesktopDBus::maximumCount), true);
        return;
    }
    const int desktop = static_cast<int>(*desktopValue);

    // Desktop ids are needed to change the current desktop
    auto watcher = new QDBusPendingCallWatcher(VirtualDesktopDBus::fetchState(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, desktop](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QVariantMap> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to query KWin virtual desktops: %1", reply.error().message()), true);
            return;
        }
        switchToDesktop(call, VirtualDesktopDBus::stateFromProperties(reply.value()), desktop);
    });
}
