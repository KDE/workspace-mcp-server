/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerProtocolManager>

class KdeWorkspaceMcpProtocolManager : public TextAutoGenerateTextMcpProtocolCore::McpProtocolServerProtocolManager
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.kde.kdeworkspacemcp")
public:
    explicit KdeWorkspaceMcpProtocolManager(QObject *parent = nullptr);
    ~KdeWorkspaceMcpProtocolManager() override;
    [[nodiscard]] bool start(const QString &url);

public Q_SLOTS:
    Q_SCRIPTABLE void reload();

private:
    void loadSettingsAndStart();
    bool mUrlFromCommandLine = false;
};
