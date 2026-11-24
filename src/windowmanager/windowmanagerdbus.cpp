/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "windowmanagerdbus.h"
#include <QDBusConnection>
#include <QDBusMessage>

using namespace Qt::Literals::StringLiterals;
namespace
{
const QString service = u"org.kde.KWin"_s;
const QString path = u"/KWin"_s;
const QString interface = u"org.kde.KWin"_s;
}

QDBusPendingCall WindowManagerDBus::showDesktop(bool show)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, u"showDesktop"_s);
    message.setArguments({show});
    return QDBusConnection::sessionBus().asyncCall(message);
}
