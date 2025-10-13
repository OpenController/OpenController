#include "SettingsDialog.h"
#include <QVBoxLayout>
#include <QGroupBox>
#include <QDialogButtonBox>
#include <QSettings>

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUI();
    loadSettings();
}

void SettingsDialog::setupUI() {
    setWindowTitle("Settings");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // UI Mode
    QGroupBox *modeGroup = new QGroupBox("UI Mode");
    QVBoxLayout *modeLayout = new QVBoxLayout(modeGroup);
    
    m_simpleModeRadio = new QRadioButton("Simple");
    m_advancedModeRadio = new QRadioButton("Advanced");
    
    modeLayout->addWidget(m_simpleModeRadio);
    modeLayout->addWidget(m_advancedModeRadio);
    
    mainLayout->addWidget(modeGroup);
    
    // General
    QGroupBox *generalGroup = new QGroupBox("General");
    QVBoxLayout *generalLayout = new QVBoxLayout(generalGroup);
    
    m_autoStartCheck = new QCheckBox("Start with Windows");
    m_minimizeToTrayCheck = new QCheckBox("Start minimized");
    m_checkUpdatesCheck = new QCheckBox("Check for updates");
    
    generalLayout->addWidget(m_autoStartCheck);
    generalLayout->addWidget(m_minimizeToTrayCheck);
    generalLayout->addWidget(m_checkUpdatesCheck);
    
    mainLayout->addWidget(generalGroup);
    
    // Buttons
    QDialogButtonBox *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel
    );
    
    connect(buttonBox, &QDialogButtonBox::accepted, this, [this]() {
        saveSettings();
        accept();
    });
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    
    mainLayout->addWidget(buttonBox);
}

void SettingsDialog::loadSettings() {
    QSettings settings;
    
    bool advancedMode = settings.value("ui/advanced_mode", false).toBool();
    m_advancedModeRadio->setChecked(advancedMode);
    m_simpleModeRadio->setChecked(!advancedMode);
    
    m_autoStartCheck->setChecked(settings.value("general/auto_start", false).toBool());
    m_minimizeToTrayCheck->setChecked(settings.value("general/minimize_to_tray", false).toBool());
    m_checkUpdatesCheck->setChecked(settings.value("general/check_updates", true).toBool());
}

void SettingsDialog::saveSettings() {
    QSettings settings;
    
    settings.setValue("ui/advanced_mode", m_advancedModeRadio->isChecked());
    settings.setValue("general/auto_start", m_autoStartCheck->isChecked());
    settings.setValue("general/minimize_to_tray", m_minimizeToTrayCheck->isChecked());
    settings.setValue("general/check_updates", m_checkUpdatesCheck->isChecked());
}

bool SettingsDialog::isAdvancedMode() const {
    return m_advancedModeRadio->isChecked();
}