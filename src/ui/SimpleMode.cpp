#include "SimpleMode.h"
#include <QVBoxLayout>
#include <QLabel>

SimpleMode::SimpleMode(QWidget *parent)
    : QWidget(parent)
    , m_hidManager(new HidManager(this))
{
    setupUI();
    
    connect(m_hidManager, &HidManager::deviceListReady, 
            this, &SimpleMode::onDeviceListReady);
    
    onRefreshControllers();
}

void SimpleMode::setupUI() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    QLabel *title = new QLabel("Controllers");
    mainLayout->addWidget(title);
    
    createControllerList();
    createNoControllerView();
    
    mainLayout->addWidget(m_controllerListContainer);
    mainLayout->addWidget(m_noControllerContainer);
    
    m_refreshButton = new QPushButton("Refresh");
    mainLayout->addWidget(m_refreshButton);
    
    connect(m_refreshButton, &QPushButton::clicked, this, &SimpleMode::onRefreshControllers);
    
    m_controllerListContainer->hide();
    m_noControllerContainer->show();
}

void SimpleMode::createControllerList() {
    m_controllerListContainer = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(m_controllerListContainer);
    
    m_controllerList = new QListWidget(this);
    connect(m_controllerList, &QListWidget::itemSelectionChanged,
            this, &SimpleMode::onControllerSelected);
    
    layout->addWidget(m_controllerList);
}

void SimpleMode::createNoControllerView() {
    m_noControllerContainer = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(m_noControllerContainer);
    
    QLabel *message = new QLabel("No Controllers Detected");
    QLabel *subMessage = new QLabel("Plug in a controller to get started");
    
    m_quickSetupButton = new QPushButton("Quick Setup New Controller");
    connect(m_quickSetupButton, &QPushButton::clicked, this, &SimpleMode::onQuickSetup);
    
    layout->addWidget(message);
    layout->addWidget(subMessage);
    layout->addWidget(m_quickSetupButton);
}

void SimpleMode::onRefreshControllers() {
    m_controllerList->clear();
    m_hidManager->startDeviceScan();
}

void SimpleMode::onDeviceListReady(const QList<DeviceInfo> &devices) {
    m_controllerList->clear();
    
    for (const DeviceInfo &device : devices) {
        QString displayText = QString("%1 (VID:%2 PID:%3)")
            .arg(device.product)
            .arg(device.vendorId, 4, 16, QChar('0'))
            .arg(device.productId, 4, 16, QChar('0'));
        
        m_controllerList->addItem(displayText);
    }
    
    bool hasControllers = (m_controllerList->count() > 0);
    m_controllerListContainer->setVisible(hasControllers);
    m_noControllerContainer->setVisible(!hasControllers);
}

void SimpleMode::onControllerSelected() {
    // TODO: Handle controller selection
}

void SimpleMode::onQuickSetup() {
    // TODO: Launch wizard
}