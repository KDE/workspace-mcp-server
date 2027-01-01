/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "screenbrightnessdbus.h"
#include "powermanagementdbus.h"
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusVariant>
#include <QVariantMap>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString screenService = u"org.kde.ScreenBrightness"_s;
const QString screenPath = u"/org/kde/ScreenBrightness"_s;
const QString screenInterface = u"org.kde.ScreenBrightness"_s;
const QString screenDisplayInterface = u"org.kde.ScreenBrightness.Display"_s;
const QString screenPropertiesInterface = u"org.freedesktop.DBus.Properties"_s;

QString displayPath(const QString &displayName)
{
    return screenPath + u'/' + displayName;
}

QDBusPendingCall displayNames()
{
    QDBusMessage message = QDBusMessage::createMethodCall(screenService, screenPath, screenPropertiesInterface, u"Get"_s);
    message.setArguments({screenInterface, u"DisplaysDBusNames"_s});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall displayProperties(const QString &displayName)
{
    QDBusMessage message = QDBusMessage::createMethodCall(screenService, displayPath(displayName), screenPropertiesInterface, u"GetAll"_s);
    message.setArguments({screenDisplayInterface});
    return QDBusConnection::sessionBus().asyncCall(message);
}

void fetchProperties(const QStringList &names,
                     QObject *context,
                     const std::function<void(const QList<ScreenBrightnessDBus::Display> &displays, const QString &error)> &finished)
{
    if (names.isEmpty()) {
        finished({}, {});
        return;
    }
    QList<QDBusPendingCall> calls;
    calls.reserve(names.size());
    for (const QString &name : names) {
        calls.append(displayProperties(name));
    }
    PowerManagementDBus::whenAllFinished(calls, context, [names, calls, finished]() {
        QList<ScreenBrightnessDBus::Display> displays;
        displays.reserve(names.size());
        for (qsizetype i = 0; i < names.size(); ++i) {
            const QDBusPendingReply<QVariantMap> reply = calls.at(i);
            if (reply.isError()) {
                finished({}, reply.error().message());
                return;
            }
            const QVariantMap properties = reply.value();
            ScreenBrightnessDBus::Display display;
            display.name = names.at(i);
            display.label = properties.value(u"Label"_s).toString();
            display.internal = properties.value(u"IsInternal"_s).toBool();
            display.brightness = properties.value(u"Brightness"_s).toInt();
            display.maxBrightness = properties.value(u"MaxBrightness"_s).toInt();
            displays.append(display);
        }
        finished(displays, {});
    });
}
}

void ScreenBrightnessDBus::fetchDisplays(QObject *context, const std::function<void(const QList<Display> &displays, const QString &error)> &finished)
{
    // context is the parent: watcher is deleted if the client cancels the request
    auto watcher = new QDBusPendingCallWatcher(displayNames(), context);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, context, [context, finished](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QDBusVariant> reply = *watcher;
        if (reply.isError()) {
            finished({}, reply.error().message());
            return;
        }
        fetchProperties(reply.value().variant().toStringList(), context, finished);
    });
}

QDBusPendingCall ScreenBrightnessDBus::setBrightness(const QString &displayName, int brightness)
{
    QDBusMessage message = QDBusMessage::createMethodCall(screenService, displayPath(displayName), screenDisplayInterface, u"SetBrightness"_s);
    // flags 0: show the brightness indicator (OSD)
    message.setArguments({brightness, 0u});
    return QDBusConnection::sessionBus().asyncCall(message);
}

int ScreenBrightnessDBus::percent(const Display &display)
{
    if (display.maxBrightness <= 0) {
        return 0;
    }
    return qRound(100.0 * display.brightness / display.maxBrightness);
}

int ScreenBrightnessDBus::brightnessFromPercent(const Display &display, int percent)
{
    // 0 is the lowest brightness known to keep the display on, not "off"
    return qRound(display.maxBrightness * percent / 100.0);
}
