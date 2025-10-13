#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QCheckBox>
#include <QRadioButton>

class SettingsDialog : public QDialog {
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget *parent = nullptr);
    
    bool isAdvancedMode() const;

private:
    void setupUI();
    void loadSettings();
    void saveSettings();
    
    // UI Mode
    QRadioButton *m_simpleModeRadio;
    QRadioButton *m_advancedModeRadio;
    
    // General (NO THEME VARIABLES)
    QCheckBox *m_autoStartCheck;
    QCheckBox *m_minimizeToTrayCheck;
    QCheckBox *m_checkUpdatesCheck;
};

#endif