#include "ChatModel.h"

ChatModel::ChatModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int ChatModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_messages.size();
}

QVariant ChatModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_messages.size()) {
        return QVariant();
    }

    const ChatMessage &message = m_messages.at(index.row());

    switch (role) {
    case IdRole:
        return message.id;
    case FromUserIdRole:
        return message.fromUserId;
    case FromUsernameRole:
        return message.fromUsername;
    case ToUserIdRole:
        return message.toUserId;
    case MessageRole:
        return message.message;
    case TimestampRole:
        return message.timestamp;
    case IsOwnMessageRole:
        return message.isOwnMessage;
    case MessageTypeRole:
        return message.messageType;
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> ChatModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "id";
    roles[FromUserIdRole] = "fromUserId";
    roles[FromUsernameRole] = "fromUsername";
    roles[ToUserIdRole] = "toUserId";
    roles[MessageRole] = "message";
    roles[TimestampRole] = "timestamp";
    roles[IsOwnMessageRole] = "isOwnMessage";
    roles[MessageTypeRole] = "messageType";
    return roles;
}

void ChatModel::addMessage(const ChatMessage &message)
{
    beginInsertRows(QModelIndex(), m_messages.size(), m_messages.size());
    m_messages.append(message);
    endInsertRows();
    emit messageCountChanged();
}

void ChatModel::addMessages(const QList<ChatMessage> &messages)
{
    if (messages.isEmpty()) {
        return;
    }
    
    int start = m_messages.size();
    int end = start + messages.size() - 1;
    
    beginInsertRows(QModelIndex(), start, end);
    m_messages.append(messages);
    endInsertRows();
    emit messageCountChanged();
}

void ChatModel::clear()
{
    if (!m_messages.isEmpty()) {
        beginResetModel();
        m_messages.clear();
        endResetModel();
        emit messageCountChanged();
    }
}

ChatMessage ChatModel::getMessage(int index) const
{
    if (index >= 0 && index < m_messages.size()) {
        return m_messages.at(index);
    }
    return ChatMessage();
}

void ChatModel::clearForUser(const QString &userId)
{
    // Remove all messages related to a specific user
    for (int i = m_messages.size() - 1; i >= 0; --i) {
        if (m_messages[i].fromUserId == userId || m_messages[i].toUserId == userId) {
            beginRemoveRows(QModelIndex(), i, i);
            m_messages.removeAt(i);
            endRemoveRows();
        }
    }
    emit messageCountChanged();
}