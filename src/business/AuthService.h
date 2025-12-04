#ifndef AUTHSERVICE_H
#define AUTHSERVICE_H

#include <QObject>
#include <QJsonObject>
#include "../network/HttpManager.h"

class AuthService : public QObject
{
    Q_OBJECT

public:
    explicit AuthService(HttpManager *httpManager, QObject *parent = nullptr);

    void login(const QString &username, const QString &password);
    void registerUser(const QString &username, const QString &email, const QString &password);
    void forgotPassword(const QString &email);
    void logout();

signals:
    void loginSuccess(const QString &token, const QJsonObject &user);
    void loginFailed(const QString &error);
    void registerSuccess();
    void registerFailed(const QString &error);
    void forgotPasswordSuccess();
    void forgotPasswordFailed(const QString &error);
    void logoutSuccess();

private slots:
    void onRequestFinished(const QString &response, bool success, int statusCode);

private:
    HttpManager *m_httpManager;
    QString m_token;
};

#endif // AUTHSERVICE_H