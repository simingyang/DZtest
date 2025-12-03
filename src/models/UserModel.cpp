#include "UserModel.h"

UserModel::UserModel(QObject *parent)
    : QObject(parent)
    , m_isLoggedIn(false)
{
}

QString UserModel::userId() const
{
    return m_userId;
}

void UserModel::setUserId(const QString &userId)
{
    if (m_userId != userId) {
        m_userId = userId;
        emit userIdChanged();
    }
}

QString UserModel::username() const
{
    return m_username;
}

void UserModel::setUsername(const QString &username)
{
    if (m_username != username) {
        m_username = username;
        emit usernameChanged();
    }
}

QString UserModel::email() const
{
    return m_email;
}

void UserModel::setEmail(const QString &email)
{
    if (m_email != email) {
        m_email = email;
        emit emailChanged();
    }
}

bool UserModel::isLoggedIn() const
{
    return m_isLoggedIn;
}

void UserModel::setIsLoggedIn(bool isLoggedIn)
{
    if (m_isLoggedIn != isLoggedIn) {
        m_isLoggedIn = isLoggedIn;
        emit isLoggedInChanged();
    }
}

QString UserModel::token() const
{
    return m_token;
}

void UserModel::setToken(const QString &token)
{
    if (m_token != token) {
        m_token = token;
        emit tokenChanged();
    }
}