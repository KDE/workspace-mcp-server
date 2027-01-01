/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "klipperdbus.h"
#include <QDBusConnection>
#include <QDBusMessage>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString service = u"org.kde.klipper"_s;
const QString path = u"/klipper"_s;
const QString interface = u"org.kde.klipper.klipper"_s;
}

QDBusPendingCall KlipperDBus::getClipboardContents()
{
    const QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"getClipboardContents"_s);
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall KlipperDBus::setClipboardContents(const QString &text)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"setClipboardContents"_s);
    message.setArguments({text});
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall KlipperDBus::getClipboardHistory()
{
    const QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"getClipboardHistoryMenu"_s);
    return QDBusConnection::sessionBus().asyncCall(message);
}

QDBusPendingCall KlipperDBus::clearClipboardHistory()
{
    const QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"clearClipboardHistory"_s);
    return QDBusConnection::sessionBus().asyncCall(message);
}
