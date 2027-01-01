/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "powermanagementdbus.h"
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <memory>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString service = u"org.kde.Solid.PowerManagement"_s;
const QString path = u"/org/kde/Solid/PowerManagement"_s;
const QString interface = u"org.kde.Solid.PowerManagement"_s;

QDBusPendingCall callMethod(const QString &method)
{
    const QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, method);
    return QDBusConnection::sessionBus().asyncCall(message);
}
}

QDBusPendingCall PowerManagementDBus::smoothedBatteryRemainingTime()
{
    return callMethod(u"smoothedBatteryRemainingTime"_s);
}

QDBusPendingCall PowerManagementDBus::chargeStartThreshold()
{
    return callMethod(u"chargeStartThreshold"_s);
}

QDBusPendingCall PowerManagementDBus::chargeStopThreshold()
{
    return callMethod(u"chargeStopThreshold"_s);
}

QDBusPendingCall PowerManagementDBus::isBatteryConservationModeEnabled()
{
    return callMethod(u"isBatteryConservationModeEnabled"_s);
}

QDBusPendingCall PowerManagementDBus::isLidPresent()
{
    return callMethod(u"isLidPresent"_s);
}

QDBusPendingCall PowerManagementDBus::isLidClosed()
{
    return callMethod(u"isLidClosed"_s);
}

void PowerManagementDBus::whenAllFinished(const QList<QDBusPendingCall> &calls, QObject *context, const std::function<void()> &finished)
{
    auto remaining = std::make_shared<qsizetype>(calls.size());
    for (const QDBusPendingCall &pendingCall : calls) {
        // context is the parent: watcher is deleted if the client cancels the request
        auto watcher = new QDBusPendingCallWatcher(pendingCall, context);
        QObject::connect(watcher, &QDBusPendingCallWatcher::finished, context, [remaining, finished](QDBusPendingCallWatcher *watcher) {
            watcher->deleteLater();
            if (--*remaining == 0) {
                finished();
            }
        });
    }
}
