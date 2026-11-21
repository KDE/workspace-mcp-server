/*
   SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "kcm_kdeworkspacemcpserver.h"
#include <KConfigGroup>
#include <KLocalizedString>
#include <KPluginFactory>
#include <KSharedConfig>
#include <QCheckBox>
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QProcess>
#include <QVBoxLayout>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolServerUtils>
#include <TextAutoGenerateTextMcpProtocolWidgets/McpProtocolServerConfigureWidget>

K_PLUGIN_CLASS_WITH_JSON(KdeWorkspaceMCPServerConfigurationModule, "kcm_kdeworkspacemcpserver.json")
using namespace Qt::Literals::StringLiterals;
KdeWorkspaceMCPServerConfigurationModule::KdeWorkspaceMCPServerConfigurationModule(QObject *parent, const KPluginMetaData &data)
    : KCModule(parent, data)
    , mMcpProtocolServerConfigureWidget(new TextAutoGenerateTextMcpProtocolWidgets::McpProtocolServerConfigureWidget(widget()))
    , mEnabled(new QCheckBox(i18n("Enabled"), widget()))
    , mConfirmModify(new QCheckBox(i18nc("@option:check", "Ask confirmation before running tools which modify data"), widget()))
{
    auto lay = new QVBoxLayout(widget());
    lay->addWidget(mEnabled);

    mConfirmModify->setObjectName(u"mConfirmModify"_s);
    lay->addWidget(mConfirmModify);

    lay->addWidget(mMcpProtocolServerConfigureWidget);
    lay->addStretch(1);

    connect(mMcpProtocolServerConfigureWidget,
            &TextAutoGenerateTextMcpProtocolWidgets::McpProtocolServerConfigureWidget::settingsChanged,
            this,
            &KdeWorkspaceMCPServerConfigurationModule::slotConfigChanged);
    connect(mEnabled, &QCheckBox::clicked, this, &KdeWorkspaceMCPServerConfigurationModule::slotConfigChanged);
    connect(mConfirmModify, &QCheckBox::clicked, this, &KdeWorkspaceMCPServerConfigurationModule::slotConfigChanged);

    connect(mEnabled,
            &QCheckBox::toggled,
            mMcpProtocolServerConfigureWidget,
            &TextAutoGenerateTextMcpProtocolWidgets::McpProtocolServerConfigureWidget::setEnabled);
    connect(mEnabled, &QCheckBox::toggled, mConfirmModify, &QCheckBox::setEnabled);
    mConfirmModify->setEnabled(false);

    mMcpProtocolServerConfigureWidget->setEnabled(false);
}

KdeWorkspaceMCPServerConfigurationModule::~KdeWorkspaceMCPServerConfigurationModule() = default;

void KdeWorkspaceMCPServerConfigurationModule::slotConfigChanged()
{
    markAsChanged();
}

void KdeWorkspaceMCPServerConfigurationModule::save()
{
    KSharedConfigPtr config = KSharedConfig::openConfig(u"kdeworkspacemcprc"_s);
    KConfigGroup group = config->group(u"General"_s);
    group.writeEntry("Enabled", mEnabled->isChecked());
    group.writeEntry("AskModify", mConfirmModify->isChecked());

    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::saveSettings(config, mMcpProtocolServerConfigureWidget->settings());
    config->sync();
    reloadServer();
    KCModule::save();
}

void KdeWorkspaceMCPServerConfigurationModule::reloadServer()
{
    const QString serviceName = u"org.kde.kdeworkspacemcp"_s;
    QDBusConnection bus = QDBusConnection::sessionBus();
    if (bus.interface()->isServiceRegistered(serviceName)) {
        const QDBusMessage msg = QDBusMessage::createMethodCall(serviceName, u"/"_s, serviceName, u"reload"_s);
        bus.asyncCall(msg);
    } else if (mEnabled->isChecked()) {
        QProcess::startDetached(u"kdeworkspacemcp"_s, {});
    }
}

void KdeWorkspaceMCPServerConfigurationModule::load()
{
    KSharedConfigPtr config = KSharedConfig::openConfig(u"kdeworkspacemcprc"_s);
    KConfigGroup group = config->group(u"General"_s);

    mEnabled->setChecked(group.readEntry("Enabled", false));
    mConfirmModify->setChecked(group.readEntry("AskModify", true));

    TextAutoGenerateTextMcpProtocolCore::McpProtocolServerUtils::loadSettings(config,
                                                                              this,
                                                                              [this](const TextAutoGenerateTextMcpProtocolCore::McpProtocolSettings &settings) {
                                                                                  mMcpProtocolServerConfigureWidget->setSettings(settings);
                                                                                  setNeedsSave(false);
                                                                              });
    KCModule::load();
}

void KdeWorkspaceMCPServerConfigurationModule::defaults()
{
    mEnabled->setChecked(false);
    mConfirmModify->setChecked(true);
    mMcpProtocolServerConfigureWidget->setSettings({});
}

#include "kcm_kdeworkspacemcpserver.moc"

#include "moc_kcm_kdeworkspacemcpserver.cpp"
