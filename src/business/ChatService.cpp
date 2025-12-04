#include "ChatService.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

ChatService::ChatService(WebSocketManager *webSocketManager, QObject *parent)
    : QObject(parent)
    , m_webSocketManager(webSocketManager)
    , m_isConnected(false)
{
    connect(m_webSocketManager, &WebSocketManager::connected, this, &ChatService::onWebSocketConnected);
    connect(m_webSocketManager, &WebSocketManager::disconnected, this, &ChatService::onWebSocketDisconnected);
    connect(m_webSocketManager, &WebSocketManager::messageReceived, this, &ChatService::onWebSocketMessageReceived);
    connect(m_webSocketManager, &WebSocketManager::error, this, &ChatService::onWebSocketError);
}

void ChatService::connectToChatServer(const QString &userId, const QString &token)
{
    m_userId = userId;
    m_token = token;
    
    // Construct WebSocket URL with authentication
    QString url = QString("ws://localhost:8080/ws/chat?userId=%1&token=%2").arg(userId).arg(token);
    m_webSocketManager->connectToServer(url);
}

void ChatService::disconnectFromChatServer()
{
    m_webSocketManager->disconnectFromServer();
}

void ChatService::sendMessage(const QString &toUserId, const QString &message)
{
    if (!m_isConnected) {
        emit error("Not connected to chat server");
        return;
    }
    
    QJsonObject msgObj;
    msgObj["type"] = "direct_message";
    msgObj["to"] = toUserId;
    msgObj["message"] = message;
    msgObj["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    
    QJsonDocument doc(msgObj);
    m_webSocketManager->sendMessage(doc.toJson());
}

void ChatService::createGroup(const QString &groupName, const QStringList &userIds)
{
    if (!m_isConnected) {
        emit error("Not connected to chat server");
        return;
    }
    
    QJsonObject msgObj;
    msgObj["type"] = "create_group";
    msgObj["group_name"] = groupName;
    QJsonArray usersArray;
    for (const QString &userId : userIds) {
        usersArray.append(userId);
    }
    msgObj["users"] = usersArray;
    
    QJsonDocument doc(msgObj);
    m_webSocketManager->sendMessage(doc.toJson());
}

void ChatService::joinGroup(const QString &groupId)
{
    if (!m_isConnected) {
        emit error("Not connected to chat server");
        return;
    }
    
    QJsonObject msgObj;
    msgObj["type"] = "join_group";
    msgObj["group_id"] = groupId;
    
    QJsonDocument doc(msgObj);
    m_webSocketManager->sendMessage(doc.toJson());
}

void ChatService::leaveGroup(const QString &groupId)
{
    if (!m_isConnected) {
        emit error("Not connected to chat server");
        return;
    }
    
    QJsonObject msgObj;
    msgObj["type"] = "leave_group";
    msgObj["group_id"] = groupId;
    
    QJsonDocument doc(msgObj);
    m_webSocketManager->sendMessage(doc.toJson());
}

void ChatService::onWebSocketConnected()
{
    m_isConnected = true;
    emit connected();
}

void ChatService::onWebSocketDisconnected()
{
    m_isConnected = false;
    emit disconnected();
}

void ChatService::onWebSocketMessageReceived(const QString &message)
{
    QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8());
    QJsonObject obj = doc.object();
    
    QString type = obj["type"].toString();
    
    if (type == "direct_message") {
        QString fromUserId = obj["from"].toString();
        QString msg = obj["message"].toString();
        QString timestamp = obj["timestamp"].toString();
        emit messageReceived(fromUserId, msg, timestamp);
    } else if (type == "group_message") {
        QString groupId = obj["group_id"].toString();
        QString fromUserId = obj["from"].toString();
        QString msg = obj["message"].toString();
        QString timestamp = obj["timestamp"].toString();
        emit groupMessageReceived(groupId, fromUserId, msg, timestamp);
    } else if (type == "system_message") {
        // Handle system messages if needed
    }
}

void ChatService::onWebSocketError(const QString &error)
{
    emit error(error);
}