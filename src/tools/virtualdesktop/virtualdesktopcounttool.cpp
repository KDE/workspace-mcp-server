/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "virtualdesktopcounttool.h"
#include "common/toolutils.h"
#include "virtualdesktopdbus.h"
#include <KLocalizedString>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerToolCall>

using namespace Qt::Literals::StringLiterals;

VirtualDesktopCountTool::VirtualDesktopCountTool() = default;
VirtualDesktopCountTool::~VirtualDesktopCountTool() = default;

TextAutoGenerateTextMcpProtocolCore::McpProtocolTool VirtualDesktopCountTool::definition() const
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolTool tool =
        TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::createTool(u"virtual_desktop_get_count"_s,
                                                                               i18n("Virtual Desktop Count"),
                                                                               u"Return the number of virtual desktops, their names and the current one"_s,
                                                                               TextAutoGenerateTextMcpProtocolCore::McpProtocolServerTool::ToolKind::ReadOnly);
    ToolUtils::addToolMeta(tool, ToolUtils::VirtualDesktop);
    return tool;
}

void VirtualDesktopCountTool::doCall(TextAutoGenerateTextMcpProtocolCore::McpProtocolServerToolCall *call)
{
    // call is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(VirtualDesktopDBus::fetchState(), call);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, call, [call](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QVariantMap> reply = *watcher;
        if (reply.isError()) {
            call->finishWithText(i18n("Unable to query KWin virtual desktops: %1", reply.error().message()), true);
            return;
        }
        const VirtualDesktopDBus::State state = VirtualDesktopDBus::stateFromProperties(reply.value());
        QStringList lines;
        lines.reserve(state.desktops.count() + 1);
        lines.append(u"Virtual desktops: %1 (rows: %2)"_s.arg(state.count).arg(state.rows));
        for (const VirtualDesktopDBus::DesktopData &desktop : state.desktops) {
            QString line = u"%1: %2"_s.arg(desktop.position + 1).arg(desktop.name);
            if (desktop.id == state.current) {
                line += u" (current)"_s;
            }
            lines.append(line);
        }
        call->finishWithText(lines.join(u'\n'));
    });
}
