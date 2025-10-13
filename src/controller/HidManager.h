#ifndef HIDMANAGER_H
#define HIDMANAGER_H

#include <QObject>
#include <QString>
#include <QList>

struct DeviceInfo {
    QString path;
    unsigned short vendorId;
    unsigned short productId;
    QString manufacturer;
    QString product;
};

class HidManager : public QObject {
    Q_OBJECT

public:
    explicit HidManager(QObject *parent = nullptr);
    ~HidManager();

public slots:
    void startDeviceScan();
    void startListening(const QString &path);
    void stop();

signals:
    void deviceListReady(const QList<DeviceInfo> &devices);
    void reportReceived(const QByteArray &data);
    void finished();

private:
    void listenLoop();
    
    bool m_stopped = false;
    QString m_selectedDevicePath;
};

#endif