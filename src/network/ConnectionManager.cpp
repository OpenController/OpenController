#include "ConnectionManager.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>
#include <QDebug>

ConnectionManager::ConnectionManager(QObject *parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_checkTimer(new QTimer(this))
    , m_status(Checking)
    , m_internetReachable(false)
    , m_apiReachable(false)
{
    connect(m_checkTimer, &QTimer::timeout, this, &ConnectionManager::checkConnection);
    QTimer::singleShot(1000, this, &ConnectionManager::checkConnection);
}

QString ConnectionManager::statusText() const {
    switch (m_status) {
        case Online: return "Online";
        case ApiDown: return "Update Check Failed";
        case Offline: return "You are offline";
        case Checking: return "Checking...";
    }
    return "";
}

QString ConnectionManager::statusColor() const {
    switch (m_status) {
        case Online: return "#28a745";
        case ApiDown: return "#ffc107";
        case Offline: return "#dc3545";
        case Checking: return "#6c757d";
    }
    return "#6c757d";
}

void ConnectionManager::checkConnection() {
    m_status = Checking;
    emit statusChanged(m_status);
    checkInternet();
}

void ConnectionManager::checkInternet() {
    QUrl url("http://www.google.com");
    QNetworkRequest request(url);
    request.setTransferTimeout(5000);
    
    QNetworkReply *reply = m_networkManager->get(request);
    
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        m_internetReachable = (reply->error() == QNetworkReply::NoError);
        reply->deleteLater();
        
        if (m_internetReachable) {
            checkApi();
        } else {
            m_status = Offline;
            emit statusChanged(m_status);
        }
    });
}

void ConnectionManager::checkApi() {
    QString githubApi = "https://api.github.com/repos/opencontroller/opencontroller/releases/latest";
    
    QUrl url(githubApi);
    QNetworkRequest request(url);
    request.setTransferTimeout(10000);
    request.setRawHeader("User-Agent", "OpenController/1.0");
    request.setRawHeader("Accept", "application/vnd.github.v3+json");
    
    QNetworkReply *reply = m_networkManager->get(request);
    
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        qDebug() << "GitHub API Response Code:" << reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        
        if (reply->error() == QNetworkReply::NoError) {
            m_apiReachable = true;
            QByteArray response = reply->readAll();
            qDebug() << "Update check successful. Response:" << response;
        } else {
            m_apiReachable = false;
            qDebug() << "Update check failed:" << reply->errorString();
            qDebug() << "HTTP Status:" << reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            qDebug() << "Response body:" << reply->readAll();
        }
        reply->deleteLater();
        
        if (m_internetReachable && m_apiReachable) {
            m_status = Online;
        } else if (m_internetReachable && !m_apiReachable) {
            m_status = ApiDown;
        } else {
            m_status = Offline;
        }
        
        emit statusChanged(m_status);
    });
}

void ConnectionManager::setAutoCheck(bool enabled, int intervalSeconds) {
    if (enabled) {
        m_checkTimer->start(intervalSeconds * 1000);
    } else {
        m_checkTimer->stop();
    }
}