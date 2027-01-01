/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "setvirtualdesktopcounttool.h"
#include "common/toolutils.h"
#include "virtualdesktopdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolArguments>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>
#include <algorithm>
#include <functional>
#include <memory>

using namespace Qt::Literals::StringLiterals;
namespace
{
// Wait for all pending calls, then report the first error (empty if all succeeded)
void waitForAll(const QList<QDBusPendingCall> &pendingCalls,
                TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call,
                const std::function<void(const QString &)> &finished)
{
    auto remaining = std::make_shared<qsizetype>(pendingCalls.count());
    auto firstError = std::make_shared<QString>();
    for (const QDBusPendingCall &pendingCall : pendingCalls) {
        auto watcher = new QDBusPendingCallWatcher(pendingCall, call);
        QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [remaining, firstError, finished](QDBusPendingCallWatcher *watcher) {
            watcher->deleteLater();
            if (watcher->isError() && firstError->isEmpty()) {
                *firstError = watcher->error().message();
            }
            if (--(*remaining) == 0) {
                finished(*firstError);
            }
        });
    }
}

void applyCount(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call, const VirtualDesktopDBus::State &state, int count)
{
    const int currentCount = static_cast<int>(state.desktops.count());
    if (count == currentCount) {
        call->finishWithText(i18np("There is already %1 virtual desktop", "There are already %1 virtual desktops", count));
        return;
    }

    QList<QDBusPendingCall> pendingCalls;
    if (count > currentCount) {
        for (int position = currentCount; position < count; ++position) {
            pendingCalls.append(VirtualDesktopDBus::createDesktop(position, i18n("Desktop %1", position + 1)));
        }
    } else {
        // Remove the last desktops: windows on them are moved by KWin to remaining desktops
        QList<VirtualDesktopDBus::DesktopData> desktops = state.desktops;
        std::ranges::sort(desktops, {}, &VirtualDesktopDBus::DesktopData::position);
        for (qsizetype i = count; i < desktops.count(); ++i) {
            pendingCalls.append(VirtualDesktopDBus::removeDesktop(desktops.at(i).id));
        }
    }

    waitForAll(pendingCalls, call, [call, count](const QString &error) {
        if (error.isEmpty()) {
            call->finishWithText(i18np("Number of virtual desktops set to %1", "Number of virtual desktops set to %1", count));
        } else {
            call->finishWithText(i18n("Unable to change the number of virtual desktops: %1", error), true);
        }
    });
}
}

SetVirtualDesktopCountTool::SetVirtualDesktopCountTool() = default;
SetVirtualDesktopCountTool::~SetVirtualDesktopCountTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool SetVirtualDesktopCountTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(
        u"virtual_desktop_set_count"_s,
        i18n("Set Virtual Desktop Count"),
        u"Change the number of virtual desktops. Desktops are added or removed at the end; windows on removed desktops are moved to remaining ones"_s,
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::Destructive,
        QMap<QString, QJsonObject>{{u"count"_s,
                                    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::schemaProperty(
                                        u"integer"_s,
                                        u"New number of virtual desktops, from 1 to %1"_s.arg(VirtualDesktopDBus::maximumCount))}},
        {u"count"_s});
    ToolUtils::addToolMeta(tool, ToolUtils::VirtualDesktop);
    return tool;
}

void SetVirtualDesktopCountTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    const std::optional<qint64> countValue = TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolArguments::integer(call->arguments().value(u"count"_s));
    if (!countValue || *countValue < 1 || *countValue > VirtualDesktopDBus::maximumCount) {
        call->finishWithText(i18n("Argument count must be an integer between 1 and %1", VirtualDesktopDBus::maximumCount), true);
        return;
    }
    const int count = static_cast<int>(*countValue);

    // Desktop ids are needed to remove desktops
    auto watcher = new QDBusPendingCallWatcher(VirtualDesktopDBus::fetchState(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call, count](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QVariantMap> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to query KWin virtual desktops: %1", reply.error().message()), true);
            return;
        }
        applyCount(call, VirtualDesktopDBus::stateFromProperties(reply.value()), count);
    });
}
