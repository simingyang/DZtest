#ifndef USERMODEL_H
#define USERMODEL_H

#include <QObject>
#include <QJsonObject>

class UserModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString userId READ userId WRITE setUserId NOTIFY userIdChanged)
    Q_PROPERTY(QString username READ username WRITE setUsername NOTIFY usernameChanged)
    Q_PROPERTY(QString email READ email WRITE setEmail NOTIFY emailChanged)
    Q_PROPERTY(bool isLoggedIn READ isLoggedIn WRITE setIsLoggedIn NOTIFY isLoggedInChanged)
    Q_PROPERTY(QString token READ token WRITE setToken NOTIFY tokenChanged)

public:
    explicit UserModel(QObject *parent = nullptr);

    QString userId() const;
    void setUserId(const QString &userId);

    QString username() const;
    void setUsername(const QString &username);

    QString email() const;
    void setEmail(const QString &email);

    bool isLoggedIn() const;
    void setIsLoggedIn(bool isLoggedIn);

    QString token() const;
    void setToken(const QString &token);

signals:
    void userIdChanged();
    void usernameChanged();
    void emailChanged();
    void isLoggedInChanged();
    void tokenChanged();

private:
    QString m_userId;
    QString m_username;
    QString m_email;
    bool m_isLoggedIn;
    QString m_token;
};

#endif // USERMODEL_H