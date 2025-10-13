#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QStackedWidget>
#include <QMenuBar>
#include <QTimer>
#include "../network/ConnectionManager.h"

class SimpleMode;
class AdvancedMode;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void onConnectionStatusChanged(ConnectionManager::ConnectionStatus status);
    void switchToSimpleMode();
    void switchToAdvancedMode();
    void showSettings();

private:
    void setupUI();
    void setupMenuBar();
    void setupStatusIndicator();
    void updateStatusIndicator();
    
    QStackedWidget *m_stackedWidget;
    SimpleMode *m_simpleMode;
    AdvancedMode *m_advancedMode;
    QLabel *m_statusLabel;
    
    ConnectionManager *m_connectionManager;
    
    bool m_isAdvancedMode;
};

#endif // MAINWINDOW_H