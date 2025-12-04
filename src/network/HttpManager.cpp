#include "HttpManager.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>
#include <QTimer>
#include <QJsonDocument>

HttpManager::HttpManager(QObject *parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_currentReply(nullptr)
{
    connect(&m_timeoutTimer, &QTimer::timeout, this, [this]() {
        if (m_currentReply) {
            m_currentReply->abort();
            emit errorOccurred("Request timeout");
        }
    });
}

HttpManager::~HttpManager()
{
}

void HttpManager::get(const QString &url, const QMap<QString, QString> &headers)
{
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    
    // Set headers
    for (auto it = headers.constBegin(); it != headers.constEnd(); ++it) {
        request.setRawHeader(it.key().toUtf8(), it.value().toUtf8());
    }
    
    m_currentReply = m_networkManager->get(request);
    connect(m_currentReply, &QNetworkReply::finished, this, &HttpManager::onReplyFinished);
    
    // Start timeout timer (30 seconds)
    m_timeoutTimer.start(30000);
}

void HttpManager::post(const QString &url, const QJsonObject &data, const QMap<QString, QString> &headers)
{
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    // Set headers
    for (auto it = headers.constBegin(); it != headers.constEnd(); ++it) {
        request.setRawHeader(it.key().toUtf8(), it.value().toUtf8());
    }
    
    QJsonDocument doc(data);
    m_currentReply = m_networkManager->post(request, doc.toJson());
    connect(m_currentReply, &QNetworkReply::finished, this, &HttpManager::onReplyFinished);
    
    // Start timeout timer (30 seconds)
    m_timeoutTimer.start(30000);
}

void HttpManager::put(const QString &url, const QJsonObject &data, const QMap<QString, QString> &headers)
{
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    // Set headers
    for (auto it = headers.constBegin(); it != headers.constEnd(); ++it) {
        request.setRawHeader(it.key().toUtf8(), it.value().toUtf8());
    }
    
    QJsonDocument doc(data);
    m_currentReply = m_networkManager->put(request, doc.toJson());
    connect(m_currentReply, &QNetworkReply::finished, this, &HttpManager::onReplyFinished);
    
    // Start timeout timer (30 seconds)
    m_timeoutTimer.start(30000);
}

void HttpManager::del(const QString &url, const QMap<QString, QString> &headers)
{
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    
    // Set headers
    for (auto it = headers.constBegin(); it != headers.constEnd(); ++it) {
        request.setRawHeader(it.key().toUtf8(), it.value().toUtf8());
    }
    
    m_currentReply = m_networkManager->deleteResource(request);
    connect(m_currentReply, &QNetworkReply::finished, this, &HttpManager::onReplyFinished);
    
    // Start timeout timer (30 seconds)
    m_timeoutTimer.start(30000);
}

void HttpManager::onReplyFinished()
{
    m_timeoutTimer.stop();
    
    if (m_currentReply->error() == QNetworkReply::NoError) {
        QByteArray response = m_currentReply->readAll();
        int statusCode = m_currentReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        emit requestFinished(QString::fromUtf8(response), true, statusCode);
    } else {
        QString error = m_currentReply->errorString();
        emit errorOccurred(error);
    }
    
    m_currentReply->deleteLater();
    m_currentReply = nullptr;
}