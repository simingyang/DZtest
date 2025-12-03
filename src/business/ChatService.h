#ifndef CHATSERVICE_H
#define CHATSERVICE_H

#include <QObject>
#include <QJsonObject>
#include "../network/WebSocketManager.h"

class ChatService : public QObject
{
    Q_OBJECT

public:
    explicit ChatService(WebSocketManager *webSocketManager, QObject *parent = nullptr);

    void connectToChatServer(const QString &userId, const QString &token);
    void disconnectFromChatServer();
    void sendMessage(const QString &toUserId, const QString &message);
    void createGroup(const QString &groupName, const QStringList &userIds);
    void joinGroup(const QString &groupId);
    void leaveGroup(const QString &groupId);

signals:
    void connected();
    void disconnected();
    void messageReceived(const QString &fromUserId, const QString &message, const QString &timestamp);
    void groupMessageReceived(const QString &groupId, const QString &fromUserId, const QString &message, const QString &timestamp);
    void error(const QString &error);

private slots:
    void onWebSocketConnected();
    void onWebSocketDisconnected();
    void onWebSocketMessageReceived(const QString &message);
    void onWebSocketError(const QString &error);

private:
    WebSocketManager *m_webSocketManager;
    QString m_userId;
    QString m_token;
    bool m_isConnected;
};

#endif // CHATSERVICE_H