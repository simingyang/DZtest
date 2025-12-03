#include "AuthService.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

AuthService::AuthService(HttpManager *httpManager, QObject *parent)
    : QObject(parent)
    , m_httpManager(httpManager)
{
    connect(m_httpManager, &HttpManager::requestFinished, this, &AuthService::onRequestFinished);
}

void AuthService::login(const QString &username, const QString &password)
{
    QJsonObject data;
    data["username"] = username;
    data["password"] = password;
    
    m_httpManager->post("http://localhost:8080/api/auth/login", data);
}

void AuthService::registerUser(const QString &username, const QString &email, const QString &password)
{
    QJsonObject data;
    data["username"] = username;
    data["email"] = email;
    data["password"] = password;
    
    m_httpManager->post("http://localhost:8080/api/auth/register", data);
}

void AuthService::forgotPassword(const QString &email)
{
    QJsonObject data;
    data["email"] = email;
    
    m_httpManager->post("http://localhost:8080/api/auth/forgot-password", data);
}

void AuthService::logout()
{
    // Clear the token
    m_token.clear();
    emit logoutSuccess();
}

void AuthService::onRequestFinished(const QString &response, bool success, int statusCode)
{
    QJsonDocument doc = QJsonDocument::fromJson(response.toUtf8());
    QJsonObject obj = doc.object();
    
    // Determine which request this response is for based on context
    // For simplicity, we'll assume the last request made determines the signal to emit
    
    if (success && statusCode >= 200 && statusCode < 300) {
        if (obj.contains("token")) {
            // Login response
            m_token = obj["token"].toString();
            QJsonObject user = obj["user"].toObject();
            emit loginSuccess(m_token, user);
        } else if (obj.contains("message") && obj["message"].toString().contains("registered")) {
            // Registration response
            emit registerSuccess();
        } else if (obj.contains("message") && obj["message"].toString().contains("password reset")) {
            // Password reset response
            emit forgotPasswordSuccess();
        }
    } else {
        QString error = obj.contains("message") ? obj["message"].toString() : "Unknown error";
        
        // Determine which request failed based on status code and context
        if (statusCode == 401 || statusCode == 400) {
            emit loginFailed(error);
        } else if (statusCode == 409) {
            emit registerFailed("User already exists");
        } else {
            emit loginFailed(error); // Default to login failed for now
        }
    }
}