#include "MainWindow.h"
#include "SimpleMode.h"
#include "AdvancedMode.h"
#include "SettingsDialog.h"
#include <QVBoxLayout>
#include <QSettings>
#include <QMenuBar>
#include <QMenu>
#include <QAction>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_connectionManager(new ConnectionManager(this))
    , m_isAdvancedMode(false)
{
    setupUI();
    setupMenuBar();
    setupStatusIndicator();
    
    // Load saved mode
    QSettings settings;
    m_isAdvancedMode = settings.value("ui/advanced_mode", false).toBool();
    
    if (m_isAdvancedMode) {
        switchToAdvancedMode();
    } else {
        switchToSimpleMode();
    }
    
    // Connect status updates
    connect(m_connectionManager, &ConnectionManager::statusChanged,
            this, &MainWindow::onConnectionStatusChanged);
    
    // Auto-check connection every 60 seconds
    m_connectionManager->setAutoCheck(true, 60);
}

MainWindow::~MainWindow() {
}

void MainWindow::setupUI() {
    setWindowTitle("OpenController");
    resize(900, 600);
    setMinimumSize(700, 500);
    
    // Central widget with stacked layout
    m_stackedWidget = new QStackedWidget(this);
    setCentralWidget(m_stackedWidget);
    
    // Create mode widgets
    m_simpleMode = new SimpleMode(this);
    m_advancedMode = new AdvancedMode(this);
    
    m_stackedWidget->addWidget(m_simpleMode);
    m_stackedWidget->addWidget(m_advancedMode);
}

void MainWindow::setupMenuBar() {
    // View menu
    QMenu *viewMenu = menuBar()->addMenu("&View");
    
    QAction *simpleModeAction = viewMenu->addAction("&Simple Mode");
    connect(simpleModeAction, &QAction::triggered, this, &MainWindow::switchToSimpleMode);
    
    QAction *advancedModeAction = viewMenu->addAction("&Advanced Mode");
    connect(advancedModeAction, &QAction::triggered, this, &MainWindow::switchToAdvancedMode);
    
    viewMenu->addSeparator();
    
    QAction *settingsAction = viewMenu->addAction("&Settings");
    connect(settingsAction, &QAction::triggered, this, &MainWindow::showSettings);
    
    // Help menu
    QMenu *helpMenu = menuBar()->addMenu("&Help");
    helpMenu->addAction("&About", []() {
        // TODO: Show about dialog
    });
}

void MainWindow::setupStatusIndicator() {
    m_statusLabel = new QLabel(this);
    m_statusLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_statusLabel->setText("⏳ Checking...");
    m_statusLabel->setStyleSheet(
        "QLabel {"
        "  color: #6c757d;"
        "  font-size: 11px;"
        "  font-weight: bold;"
        "  padding: 6px 12px;"
        "  background-color: rgba(0, 0, 0, 0.05);"
        "  border-radius: 4px;"
        "}"
    );
    
    // Position in top-right (will be repositioned in resizeEvent)
    m_statusLabel->setFixedHeight(28);
    updateStatusIndicator();
}

void MainWindow::updateStatusIndicator() {
    int menuBarHeight = menuBar()->height();
    int statusWidth = 200;
    int margin = 10;
    
    m_statusLabel->setGeometry(
        width() - statusWidth - margin,
        menuBarHeight + margin,
        statusWidth,
        28
    );
    
    // Raise to front
    m_statusLabel->raise();
}

void MainWindow::onConnectionStatusChanged(ConnectionManager::ConnectionStatus status) {
    QString text = m_connectionManager->statusText();
    QString color = m_connectionManager->statusColor();
    
    m_statusLabel->setText(text);
    m_statusLabel->setStyleSheet(QString(
        "QLabel {"
        "  color: %1;"
        "  font-size: 11px;"
        "  font-weight: bold;"
        "  padding: 6px 12px;"
        "  background-color: rgba(0, 0, 0, 0.05);"
        "  border-radius: 4px;"
        "}"
    ).arg(color));
    
    m_statusLabel->show();
    
    // Auto-hide if online after 10 seconds
    if (status == ConnectionManager::Online) {
        QTimer::singleShot(10000, this, [this, status]() {
            if (m_connectionManager->status() == status) {
                m_statusLabel->hide();
            }
        });
    }
}

void MainWindow::switchToSimpleMode() {
    m_stackedWidget->setCurrentWidget(m_simpleMode);
    m_isAdvancedMode = false;
    
    QSettings settings;
    settings.setValue("ui/advanced_mode", false);
}

void MainWindow::switchToAdvancedMode() {
    m_stackedWidget->setCurrentWidget(m_advancedMode);
    m_isAdvancedMode = true;
    
    QSettings settings;
    settings.setValue("ui/advanced_mode", true);
}

void MainWindow::showSettings() {
    SettingsDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        // Settings saved, reload if needed
        bool newAdvancedMode = dialog.isAdvancedMode();
        if (newAdvancedMode != m_isAdvancedMode) {
            if (newAdvancedMode) {
                switchToAdvancedMode();
            } else {
                switchToSimpleMode();
            }
        }
    }
}

void MainWindow::resizeEvent(QResizeEvent *event) {
    QMainWindow::resizeEvent(event);
    updateStatusIndicator();
}