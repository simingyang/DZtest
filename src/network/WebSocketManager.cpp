#include "WebSocketManager.h"
#include <QWebSocket>
#include <QTimer>
#include <QUrl>

WebSocketManager::WebSocketManager(QObject *parent)
    : QObject(parent)
    , m_webSocket(new QWebSocket())
    , m_reconnectAttempts(0)
    , m_isConnected(false)
{
    connect(m_webSocket, &QWebSocket::connected, this, &WebSocketManager::onConnected);
    connect(m_webSocket, &QWebSocket::disconnected, this, &WebSocketManager::onDisconnected);
    connect(m_webSocket, &QWebSocket::textMessageReceived, this, &WebSocketManager::onTextMessageReceived);
    connect(m_webSocket, QOverload<QAbstractSocket::SocketError>::of(&QWebSocket::error),
            this, &WebSocketManager::onError);
    
    connect(&m_reconnectTimer, &QTimer::timeout, this, [this]() {
        if (!m_isConnected) {
            m_reconnectAttempts++;
            // Try to reconnect up to 5 times
            if (m_reconnectAttempts <= 5) {
                m_webSocket->open(m_webSocket->requestUrl());
            } else {
                m_reconnectTimer.stop();
            }
        }
    });
}

WebSocketManager::~WebSocketManager()
{
    if (m_webSocket->state() == QAbstractSocket::ConnectedState) {
        m_webSocket->close();
    }
    m_webSocket->deleteLater();
}

void WebSocketManager::connectToServer(const QString &url)
{
    if (m_webSocket->state() == QAbstractSocket::ConnectedState) {
        m_webSocket->close();
    }
    
    m_webSocket->open(QUrl(url));
}

void WebSocketManager::disconnectFromServer()
{
    if (m_webSocket->state() == QAbstractSocket::ConnectedState) {
        m_webSocket->close();
    }
}

void WebSocketManager::sendMessage(const QString &message)
{
    if (m_isConnected) {
        m_webSocket->sendTextMessage(message);
    } else {
        // Queue message if not connected
        m_messageQueue.enqueue(message);
    }
}

bool WebSocketManager::isConnected() const
{
    return m_isConnected;
}

void WebSocketManager::onConnected()
{
    m_isConnected = true;
    m_reconnectAttempts = 0;
    m_reconnectTimer.stop();
    emit connected();
    
    // Send any queued messages
    while (!m_messageQueue.isEmpty()) {
        m_webSocket->sendTextMessage(m_messageQueue.dequeue());
    }
}

void WebSocketManager::onDisconnected()
{
    m_isConnected = false;
    emit disconnected();
    
    // Start reconnect timer with 5 second delay
    m_reconnectTimer.start(5000);
}

void WebSocketManager::onTextMessageReceived(const QString &message)
{
    emit messageReceived(message);
}

void WebSocketManager::onError(QAbstractSocket::SocketError error)
{
    emit error(QString("WebSocket error: %1").arg(error));
}