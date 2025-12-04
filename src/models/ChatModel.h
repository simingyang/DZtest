#ifndef CHATMODEL_H
#define CHATMODEL_H

#include <QObject>
#include <QAbstractListModel>
#include <QList>
#include <QDateTime>

struct ChatMessage {
    QString id;
    QString fromUserId;
    QString fromUsername;
    QString toUserId;
    QString message;
    QString timestamp;
    bool isOwnMessage;
    QString messageType; // "direct", "group"
};

class ChatModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum ChatRoles {
        IdRole = Qt::UserRole + 1,
        FromUserIdRole,
        FromUsernameRole,
        ToUserIdRole,
        MessageRole,
        TimestampRole,
        IsOwnMessageRole,
        MessageTypeRole
    };

    explicit ChatModel(QObject *parent = nullptr);

    // QAbstractItemModel interface
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Custom methods
    void addMessage(const ChatMessage &message);
    void addMessages(const QList<ChatMessage> &messages);
    void clear();
    ChatMessage getMessage(int index) const;
    void clearForUser(const QString &userId);

signals:
    void messageCountChanged();

private:
    QList<ChatMessage> m_messages;
};

#endif // CHATMODEL_H