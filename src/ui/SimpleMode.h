#ifndef SIMPLEMODE_H
#define SIMPLEMODE_H

#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include "../controller/HidManager.h"

class SimpleMode : public QWidget {
    Q_OBJECT

public:
    explicit SimpleMode(QWidget *parent = nullptr);

private slots:
    void onRefreshControllers();
    void onControllerSelected();
    void onQuickSetup();
    void onDeviceListReady(const QList<DeviceInfo> &devices);

private:
    void setupUI();
    void createControllerList();
    void createNoControllerView();
    
    QWidget *m_controllerListContainer;
    QWidget *m_noControllerContainer;
    QListWidget *m_controllerList;
    QPushButton *m_refreshButton;
    QPushButton *m_quickSetupButton;
    
    HidManager *m_hidManager;
};

#endif