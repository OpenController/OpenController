#ifndef ADVANCEDMODE_H
#define ADVANCEDMODE_H

#include <QWidget>
#include <QTabWidget>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QTableWidget>
#include <QTextEdit>
#include <QSpinBox>
#include <QLineEdit>
#include <QMap>
#include "../controller/HidManager.h"

struct ByteStats {
    int minValue = 255;
    int maxValue = 0;
    int currentValue = 0;
    int changeCount = 0;
    bool hasChanged = false;
};

class AdvancedMode : public QWidget {
    Q_OBJECT

public:
    explicit AdvancedMode(QWidget *parent = nullptr);

private slots:
    void onDeviceListReady(const QList<DeviceInfo> &devices);
    void onRefreshDevices();
    void onStartCapture();
    void onStopCapture();
    void onReportReceived(const QByteArray &data);
    
    // Analysis
    void onClearAnalysis();
    void onExportAnalysis();
    
    // Mapping
    void onNewMapping();
    void onLoadMapping();
    void onSaveMapping();
    void onValidateMapping();
    void onTestMapping();
    void onUploadMapping();

private:
    void setupUI();
    QWidget* createCaptureTab();
    QWidget* createAnalysisTab();
    QWidget* createMappingTab();
    
    void updateByteAnalysis(const QByteArray &data);
    
    QTabWidget *m_tabWidget;
    
    // Capture tab
    QComboBox *m_deviceCombo;
    QLabel *m_packetCountLabel;
    QLabel *m_latestPacketLabel;
    QPushButton *m_startCaptureButton;
    QPushButton *m_stopCaptureButton;
    QPushButton *m_refreshDevicesButton;
    
    // Analysis tab
    QTableWidget *m_byteTable;
    QLabel *m_analysisInfoLabel;
    QPushButton *m_clearAnalysisButton;
    QPushButton *m_exportAnalysisButton;
    QMap<int, ByteStats> m_byteStatistics;
    QByteArray m_previousPacket;
    
    // Mapping tab
    QTextEdit *m_mappingEditor;
    QLabel *m_mappingStatusLabel;
    QPushButton *m_newMappingButton;
    QPushButton *m_loadMappingButton;
    QPushButton *m_saveMappingButton;
    QPushButton *m_validateMappingButton;
    QPushButton *m_testMappingButton;
    QPushButton *m_uploadMappingButton;
    QLineEdit *m_controllerNameEdit;
    QLineEdit *m_vidEdit;
    QLineEdit *m_pidEdit;
    
    HidManager *m_hidManager;
    QList<DeviceInfo> m_detectedDevices;
    int m_packetCount;
    int m_packetSize;
};

#endif