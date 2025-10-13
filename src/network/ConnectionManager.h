#ifndef CONNECTIONMANAGER_H
#define CONNECTIONMANAGER_H

#include <QObject>
#include <QTimer>
#include <QNetworkAccessManager>

class ConnectionManager : public QObject {
    Q_OBJECT

public:
    enum ConnectionStatus {
        Online,
        ApiDown,
        Offline,
        Checking
    };
    Q_ENUM(ConnectionStatus)

    explicit ConnectionManager(QObject *parent = nullptr);
    
    ConnectionStatus status() const { return m_status; }
    QString statusText() const;
    QString statusColor() const;
    
    void checkConnection();
    void setAutoCheck(bool enabled, int intervalSeconds = 60);

signals:
    void statusChanged(ConnectionStatus status);

private:
    void checkInternet();
    void checkApi();
    
    QNetworkAccessManager *m_networkManager;
    QTimer *m_checkTimer;
    ConnectionStatus m_status;
    bool m_internetReachable;
    bool m_apiReachable;
};

#endif