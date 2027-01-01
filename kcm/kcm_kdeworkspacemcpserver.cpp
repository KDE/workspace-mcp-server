/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "kcm_kdeworkspacemcpserver.h"
#include <KPluginFactory>
#include <QVBoxLayout>
#include <TextAutoGenerateTextMcpProtocolWidgets/MCPServerConfigurationModuleWidget>

K_PLUGIN_CLASS_WITH_JSON(KdeWorkspaceMCPServerConfigurationModule, "kcm_kdeworkspacemcpserver.json")
using namespace Qt::Literals::StringLiterals;
KdeWorkspaceMCPServerConfigurationModule::KdeWorkspaceMCPServerConfigurationModule(QObject *parent, const KPluginMetaData &data)
    : KCModule(parent, data)
    , mConfigurationWidget(new TextAutoGenerateTextMcpProtocolWidgets::MCPServerConfigurationModuleWidget(widget()))
{
    auto lay = new QVBoxLayout(widget());
    lay->setContentsMargins({});
    lay->addWidget(mConfigurationWidget);

    mConfigurationWidget->setConfigName(u"kdeworkspacemcprc"_s);
    mConfigurationWidget->setDbusName(u"org.kde.kdeworkspacemcp"_s);
    mConfigurationWidget->setExecName(u"kdeworkspacemcp"_s);

    connect(mConfigurationWidget,
            &TextAutoGenerateTextMcpProtocolWidgets::MCPServerConfigurationModuleWidget::configureChanged,
            this,
            &KdeWorkspaceMCPServerConfigurationModule::markAsChanged);
    connect(mConfigurationWidget,
            &TextAutoGenerateTextMcpProtocolWidgets::MCPServerConfigurationModuleWidget::needSave,
            this,
            &KdeWorkspaceMCPServerConfigurationModule::setNeedsSave);
}

KdeWorkspaceMCPServerConfigurationModule::~KdeWorkspaceMCPServerConfigurationModule() = default;

void KdeWorkspaceMCPServerConfigurationModule::save()
{
    mConfigurationWidget->save();
    KCModule::save();
}

void KdeWorkspaceMCPServerConfigurationModule::load()
{
    mConfigurationWidget->load();
    KCModule::load();
}

void KdeWorkspaceMCPServerConfigurationModule::defaults()
{
    mConfigurationWidget->defaults();
    KCModule::defaults();
}

#include "kcm_kdeworkspacemcpserver.moc"

#include "moc_kcm_kdeworkspacemcpserver.cpp"
