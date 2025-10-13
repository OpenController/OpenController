#include "AdvancedMode.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QThread>
#include <QDebug>
#include <QHeaderView>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>
#include <QGroupBox>

AdvancedMode::AdvancedMode(QWidget *parent)
    : QWidget(parent)
    , m_hidManager(new HidManager(this))
    , m_packetCount(0)
    , m_packetSize(0)
{
    setupUI();
    
    connect(m_hidManager, &HidManager::deviceListReady,
            this, &AdvancedMode::onDeviceListReady);
    connect(m_hidManager, &HidManager::reportReceived,
            this, &AdvancedMode::onReportReceived);
    
    onRefreshDevices();
}

void AdvancedMode::setupUI() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    QLabel *title = new QLabel("Advanced Mode");
    QFont titleFont = title->font();
    titleFont.setPointSize(14);
    titleFont.setBold(true);
    title->setFont(titleFont);
    mainLayout->addWidget(title);
    
    m_tabWidget = new QTabWidget(this);
    m_tabWidget->addTab(createCaptureTab(), "Packet Capture");
    m_tabWidget->addTab(createAnalysisTab(), "Byte Analysis");
    m_tabWidget->addTab(createMappingTab(), "Mapping Editor");
    
    mainLayout->addWidget(m_tabWidget);
}

QWidget* AdvancedMode::createCaptureTab() {
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setSpacing(10);
    
    // Device selection
    QHBoxLayout *deviceLayout = new QHBoxLayout();
    deviceLayout->addWidget(new QLabel("Device:"));
    
    m_deviceCombo = new QComboBox();
    m_deviceCombo->setMinimumWidth(300);
    deviceLayout->addWidget(m_deviceCombo);
    
    m_refreshDevicesButton = new QPushButton("Refresh");
    connect(m_refreshDevicesButton, &QPushButton::clicked, this, &AdvancedMode::onRefreshDevices);
    deviceLayout->addWidget(m_refreshDevicesButton);
    
    deviceLayout->addStretch();
    layout->addLayout(deviceLayout);
    
    // Control buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    m_startCaptureButton = new QPushButton("Start Capture");
    connect(m_startCaptureButton, &QPushButton::clicked, this, &AdvancedMode::onStartCapture);
    
    m_stopCaptureButton = new QPushButton("Stop");
    m_stopCaptureButton->setEnabled(false);
    connect(m_stopCaptureButton, &QPushButton::clicked, this, &AdvancedMode::onStopCapture);
    
    buttonLayout->addWidget(m_startCaptureButton);
    buttonLayout->addWidget(m_stopCaptureButton);
    buttonLayout->addStretch();
    
    layout->addLayout(buttonLayout);
    
    // Packet counter
    m_packetCountLabel = new QLabel("Packets received: 0");
    QFont counterFont = m_packetCountLabel->font();
    counterFont.setPointSize(12);
    counterFont.setBold(true);
    m_packetCountLabel->setFont(counterFont);
    layout->addWidget(m_packetCountLabel);
    
    // Latest packet display
    QLabel *latestLabel = new QLabel("Latest Packet:");
    layout->addWidget(latestLabel);
    
    m_latestPacketLabel = new QLabel("No data");
    m_latestPacketLabel->setFont(QFont("Consolas", 10));
    m_latestPacketLabel->setWordWrap(true);
    m_latestPacketLabel->setMinimumHeight(100);
    layout->addWidget(m_latestPacketLabel);
    
    layout->addStretch();
    
    return tab;
}

QWidget* AdvancedMode::createAnalysisTab() {
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(10, 10, 10, 10);
    
    // Info label
    m_analysisInfoLabel = new QLabel("Start packet capture to analyze bytes");
    layout->addWidget(m_analysisInfoLabel);
    
    // Action buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    m_clearAnalysisButton = new QPushButton("Clear Analysis");
    connect(m_clearAnalysisButton, &QPushButton::clicked, this, &AdvancedMode::onClearAnalysis);
    buttonLayout->addWidget(m_clearAnalysisButton);
    
    m_exportAnalysisButton = new QPushButton("Export to Mapping");
    connect(m_exportAnalysisButton, &QPushButton::clicked, this, &AdvancedMode::onExportAnalysis);
    buttonLayout->addWidget(m_exportAnalysisButton);
    
    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);
    
    // Byte table
    m_byteTable = new QTableWidget();
    m_byteTable->setColumnCount(6);
    m_byteTable->setHorizontalHeaderLabels({"Byte", "Current", "Min", "Max", "Changes", "Type"});
    m_byteTable->horizontalHeader()->setStretchLastSection(true);
    m_byteTable->setAlternatingRowColors(true);
    m_byteTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    
    layout->addWidget(m_byteTable);
    
    return tab;
}

QWidget* AdvancedMode::createMappingTab() {
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setContentsMargins(10, 10, 10, 10);
    
    // Controller info section
    QGroupBox *infoGroup = new QGroupBox("Controller Information");
    QHBoxLayout *infoLayout = new QHBoxLayout(infoGroup);
    
    infoLayout->addWidget(new QLabel("Name:"));
    m_controllerNameEdit = new QLineEdit();
    m_controllerNameEdit->setPlaceholderText("e.g., PS5 DualSense");
    infoLayout->addWidget(m_controllerNameEdit);
    
    infoLayout->addWidget(new QLabel("VID:"));
    m_vidEdit = new QLineEdit();
    m_vidEdit->setPlaceholderText("0x054c");
    m_vidEdit->setMaximumWidth(80);
    infoLayout->addWidget(m_vidEdit);
    
    infoLayout->addWidget(new QLabel("PID:"));
    m_pidEdit = new QLineEdit();
    m_pidEdit->setPlaceholderText("0x0ce6");
    m_pidEdit->setMaximumWidth(80);
    infoLayout->addWidget(m_pidEdit);
    
    layout->addWidget(infoGroup);
    
    // Action buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    m_newMappingButton = new QPushButton("New Template");
    connect(m_newMappingButton, &QPushButton::clicked, this, &AdvancedMode::onNewMapping);
    buttonLayout->addWidget(m_newMappingButton);
    
    m_loadMappingButton = new QPushButton("Load from File");
    connect(m_loadMappingButton, &QPushButton::clicked, this, &AdvancedMode::onLoadMapping);
    buttonLayout->addWidget(m_loadMappingButton);
    
    m_saveMappingButton = new QPushButton("Save to File");
    connect(m_saveMappingButton, &QPushButton::clicked, this, &AdvancedMode::onSaveMapping);
    buttonLayout->addWidget(m_saveMappingButton);
    
    m_validateMappingButton = new QPushButton("Validate");
    connect(m_validateMappingButton, &QPushButton::clicked, this, &AdvancedMode::onValidateMapping);
    buttonLayout->addWidget(m_validateMappingButton);
    
    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);
    
    // Status label
    m_mappingStatusLabel = new QLabel("Ready");
    layout->addWidget(m_mappingStatusLabel);
    
    // JSON editor
    QLabel *editorLabel = new QLabel("Mapping JSON:");
    layout->addWidget(editorLabel);
    
    m_mappingEditor = new QTextEdit();
    m_mappingEditor->setFont(QFont("Consolas", 10));
    m_mappingEditor->setPlaceholderText("Click 'New Template' to start or 'Load from File' to open existing mapping");
    layout->addWidget(m_mappingEditor);
    
    // Bottom buttons
    QHBoxLayout *bottomLayout = new QHBoxLayout();
    
    m_testMappingButton = new QPushButton("Test Mapping");
    m_testMappingButton->setEnabled(false);
    connect(m_testMappingButton, &QPushButton::clicked, this, &AdvancedMode::onTestMapping);
    bottomLayout->addWidget(m_testMappingButton);
    
    m_uploadMappingButton = new QPushButton("Upload to API");
    m_uploadMappingButton->setEnabled(false);
    connect(m_uploadMappingButton, &QPushButton::clicked, this, &AdvancedMode::onUploadMapping);
    bottomLayout->addWidget(m_uploadMappingButton);
    
    bottomLayout->addStretch();
    layout->addLayout(bottomLayout);
    
    return tab;
}

void AdvancedMode::onRefreshDevices() {
    qDebug() << "Advanced Mode: Refreshing devices...";
    m_deviceCombo->clear();
    m_deviceCombo->addItem("Scanning...");
    m_deviceCombo->setEnabled(false);
    m_refreshDevicesButton->setEnabled(false);
    
    m_hidManager->startDeviceScan();
}

void AdvancedMode::onDeviceListReady(const QList<DeviceInfo> &devices) {
    qDebug() << "Advanced Mode: Found" << devices.count() << "controllers";
    
    m_detectedDevices = devices;
    m_deviceCombo->clear();
    
    if (devices.isEmpty()) {
        m_deviceCombo->addItem("No devices detected");
        m_startCaptureButton->setEnabled(false);
    } else {
        for (const DeviceInfo &device : devices) {
            QString displayText = QString("%1 (VID:%2 PID:%3)")
                .arg(device.product.isEmpty() ? "Unknown Device" : device.product)
                .arg(device.vendorId, 4, 16, QChar('0'))
                .arg(device.productId, 4, 16, QChar('0'));
            
            m_deviceCombo->addItem(displayText);
        }
        m_startCaptureButton->setEnabled(true);
    }
    
    m_deviceCombo->setEnabled(true);
    m_refreshDevicesButton->setEnabled(true);
}

void AdvancedMode::onStartCapture() {
    int index = m_deviceCombo->currentIndex();
    if (index < 0 || index >= m_detectedDevices.count()) {
        return;
    }
    
    const DeviceInfo &device = m_detectedDevices[index];
    qDebug() << "Starting capture for:" << device.product;
    
    // Auto-fill controller info in mapping tab
    m_controllerNameEdit->setText(device.product);
    m_vidEdit->setText(QString("0x%1").arg(device.vendorId, 4, 16, QChar('0')));
    m_pidEdit->setText(QString("0x%1").arg(device.productId, 4, 16, QChar('0')));
    
    m_packetCount = 0;
    m_byteStatistics.clear();
    m_previousPacket.clear();
    m_packetCountLabel->setText("Packets received: 0");
    m_latestPacketLabel->setText("Waiting for data...");
    
    m_startCaptureButton->setEnabled(false);
    m_stopCaptureButton->setEnabled(true);
    m_deviceCombo->setEnabled(false);
    m_refreshDevicesButton->setEnabled(false);
    
    QThread *thread = new QThread;
    m_hidManager->moveToThread(thread);
    
    connect(thread, &QThread::started, [this, device]() {
        m_hidManager->startListening(device.path);
    });
    
    connect(m_hidManager, &HidManager::finished, thread, &QThread::quit);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);
    
    thread->start();
}

void AdvancedMode::onStopCapture() {
    qDebug() << "Stopping capture";
    
    m_hidManager->stop();
    
    m_startCaptureButton->setEnabled(true);
    m_stopCaptureButton->setEnabled(false);
    m_deviceCombo->setEnabled(true);
    m_refreshDevicesButton->setEnabled(true);
}

void AdvancedMode::onReportReceived(const QByteArray &data) {
    m_packetCount++;
    m_packetCountLabel->setText(QString("Packets received: %1").arg(m_packetCount));
    
    // Update latest packet display
    QString hexString;
    for (int i = 0; i < data.size(); ++i) {
        hexString += QString("%1 ").arg((unsigned char)data[i], 2, 16, QChar('0')).toUpper();
        if ((i + 1) % 16 == 0) {
            hexString += "\n";
        }
    }
    m_latestPacketLabel->setText(hexString);
    
    // Update byte analysis
    updateByteAnalysis(data);
}

void AdvancedMode::updateByteAnalysis(const QByteArray &data) {
    if (m_packetSize == 0) {
        m_packetSize = data.size();
        m_byteTable->setRowCount(m_packetSize);
    }
    
    for (int i = 0; i < data.size(); ++i) {
        unsigned char value = (unsigned char)data[i];
        
        if (!m_byteStatistics.contains(i)) {
            m_byteStatistics[i] = ByteStats();
        }
        
        ByteStats &stats = m_byteStatistics[i];
        
        // Track changes
        if (stats.currentValue != value) {
            stats.changeCount++;
            stats.hasChanged = true;
        }
        
        stats.currentValue = value;
        stats.minValue = qMin(stats.minValue, (int)value);
        stats.maxValue = qMax(stats.maxValue, (int)value);
        
        // Update table
        if (!m_byteTable->item(i, 0)) {
            for (int col = 0; col < 6; ++col) {
                m_byteTable->setItem(i, col, new QTableWidgetItem());
            }
        }
        
        m_byteTable->item(i, 0)->setText(QString::number(i));
        m_byteTable->item(i, 1)->setText(QString("0x%1 (%2)").arg(value, 2, 16, QChar('0')).arg(value));
        m_byteTable->item(i, 2)->setText(QString::number(stats.minValue));
        m_byteTable->item(i, 3)->setText(QString::number(stats.maxValue));
        m_byteTable->item(i, 4)->setText(QString::number(stats.changeCount));
        
        // Auto-detect type
        QString type = "Unknown";
        if (stats.changeCount == 0) {
            type = "Static";
        } else if (stats.minValue == 0 && stats.maxValue == 1) {
            type = "Button?";
        } else if (stats.maxValue - stats.minValue > 100) {
            type = "Axis?";
        } else if (stats.changeCount > 100) {
            type = "Gyro?";
        }
        
        m_byteTable->item(i, 5)->setText(type);
    }
    
    m_analysisInfoLabel->setText(QString("Analyzing %1 bytes - %2 packets captured")
        .arg(m_packetSize).arg(m_packetCount));
    
    m_previousPacket = data;
}

void AdvancedMode::onClearAnalysis() {
    m_byteStatistics.clear();
    m_byteTable->setRowCount(0);
    m_packetCount = 0;
    m_packetSize = 0;
    m_analysisInfoLabel->setText("Analysis cleared");
}

void AdvancedMode::onExportAnalysis() {
    if (m_byteStatistics.isEmpty()) {
        QMessageBox::warning(this, "No Data", "No analysis data to export. Start packet capture first.");
        return;
    }
    
    // Switch to mapping tab and auto-generate template
    m_tabWidget->setCurrentIndex(2);
    onNewMapping();
    
    QMessageBox::information(this, "Exported", 
        QString("Created mapping template with %1 detected bytes.\n\nNow manually assign buttons/axes based on the analysis.")
        .arg(m_byteStatistics.size()));
}

void AdvancedMode::onNewMapping() {
    QString templateJson = R"({
  "version": "1.0",
  "controller": {
    "vid": "%VID%",
    "pid": "%PID%",
    "name": "%NAME%"
  },
  "inputs": {
    "buttons": {
      "A": {"byte": 5, "bit": 0},
      "B": {"byte": 5, "bit": 1},
      "X": {"byte": 5, "bit": 2},
      "Y": {"byte": 5, "bit": 3}
    },
    "axes": {
      "leftStickX": {"byte": 6, "min": 0, "max": 255, "deadzone": 10},
      "leftStickY": {"byte": 7, "min": 0, "max": 255, "deadzone": 10, "invert": true},
      "rightStickX": {"byte": 8, "min": 0, "max": 255, "deadzone": 10},
      "rightStickY": {"byte": 9, "min": 0, "max": 255, "deadzone": 10, "invert": true}
    },
    "triggers": {
      "LT": {"byte": 10, "min": 0, "max": 255},
      "RT": {"byte": 11, "min": 0, "max": 255}
    }
  },
  "gyro": {
    "enabled": false,
    "pitch": {"byte": 12, "scale": 0.0001},
    "yaw": {"byte": 14, "scale": 0.0001},
    "roll": {"byte": 16, "scale": 0.0001}
  }
})";
    
    templateJson.replace("%VID%", m_vidEdit->text());
    templateJson.replace("%PID%", m_pidEdit->text());
    templateJson.replace("%NAME%", m_controllerNameEdit->text());
    
    m_mappingEditor->setPlainText(templateJson);
    m_mappingStatusLabel->setText("Template created - modify byte numbers based on analysis");
    m_testMappingButton->setEnabled(true);
    m_uploadMappingButton->setEnabled(true);
}

void AdvancedMode::onLoadMapping() {
    QString fileName = QFileDialog::getOpenFileName(this, 
        "Load Mapping", "", "JSON Files (*.json);;All Files (*)");
    
    if (fileName.isEmpty()) return;
    
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(this, "Error", "Could not open file");
        return;
    }
    
    m_mappingEditor->setPlainText(file.readAll());
    m_mappingStatusLabel->setText("Loaded: " + QFileInfo(fileName).fileName());
    m_testMappingButton->setEnabled(true);
    m_uploadMappingButton->setEnabled(true);
}

void AdvancedMode::onSaveMapping() {
    QString fileName = QFileDialog::getSaveFileName(this,
        "Save Mapping", m_controllerNameEdit->text() + ".json", 
        "JSON Files (*.json)");
    
    if (fileName.isEmpty()) return;
    
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(this, "Error", "Could not save file");
        return;
    }
    
    file.write(m_mappingEditor->toPlainText().toUtf8());
    m_mappingStatusLabel->setText("Saved: " + QFileInfo(fileName).fileName());
}

void AdvancedMode::onValidateMapping() {
    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(m_mappingEditor->toPlainText().toUtf8(), &error);
    
    if (doc.isNull()) {
        m_mappingStatusLabel->setText("❌ Invalid JSON: " + error.errorString());
        return;
    }
    
    QJsonObject root = doc.object();
    
    // Validate required fields
    if (!root.contains("version") || !root.contains("controller") || !root.contains("inputs")) {
        m_mappingStatusLabel->setText("❌ Missing required fields (version, controller, inputs)");
        return;
    }
    
    m_mappingStatusLabel->setText("✅ Mapping is valid!");
}

void AdvancedMode::onTestMapping() {
    // TODO: Implement live testing (apply mapping to current capture)
    QMessageBox::information(this, "Test Mapping", 
        "Testing feature coming soon!\n\nThis will apply the mapping to live controller input and show the virtual Xbox controller output.");
}

void AdvancedMode::onUploadMapping() {
    // TODO: Upload to API
    QMessageBox::information(this, "Upload Mapping",
        "Upload to API coming soon!\n\nThis will submit your mapping to the OpenController repository for community use.");
}