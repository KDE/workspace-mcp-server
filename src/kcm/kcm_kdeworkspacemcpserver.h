/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/
#pragma once
#include <KCModule>
class QCheckBox;
namespace TextAutoGenerateTextMcpProtocolWidgets
{
class McpProtocolServerConfigureWidget;
}
class KdeWorkspaceMCPServerConfigurationModule : public KCModule
{
    Q_OBJECT
public:
    explicit KdeWorkspaceMCPServerConfigurationModule(QObject *parent, const KPluginMetaData &data);
    ~KdeWorkspaceMCPServerConfigurationModule() override;
    void load() override;
    void save() override;
    void defaults() override;

private:
    void slotConfigChanged();
    void reloadServer();
    TextAutoGenerateTextMcpProtocolWidgets::McpProtocolServerConfigureWidget *const mMcpProtocolServerConfigureWidget;
    QCheckBox *const mEnabled;
    QCheckBox *const mConfirmModify;
};
