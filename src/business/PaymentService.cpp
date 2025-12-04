#include "PaymentService.h"
#include <QJsonDocument>
#include <QJsonObject>

PaymentService::PaymentService(HttpManager *httpManager, QObject *parent)
    : QObject(parent)
    , m_httpManager(httpManager)
{
    connect(m_httpManager, &HttpManager::requestFinished, this, &PaymentService::onRequestFinished);
}

void PaymentService::createPayment(const QJsonObject &paymentData, const QString &token)
{
    m_currentRequestType = "createPayment";
    QMap<QString, QString> headers;
    headers["Authorization"] = "Bearer " + token;
    m_httpManager->post("http://localhost:8080/api/payments", paymentData, headers);
}

void PaymentService::getPaymentStatus(const QString &paymentId, const QString &token)
{
    m_currentRequestType = "getPaymentStatus";
    QMap<QString, QString> headers;
    headers["Authorization"] = "Bearer " + token;
    QString url = QString("http://localhost:8080/api/payments/%1/status").arg(paymentId);
    m_httpManager->get(url, headers);
}

void PaymentService::processRefund(const QString &paymentId, const QString &token)
{
    m_currentRequestType = "processRefund";
    QMap<QString, QString> headers;
    headers["Authorization"] = "Bearer " + token;
    QString url = QString("http://localhost:8080/api/payments/%1/refund").arg(paymentId);
    QJsonObject data; // Empty data for refund request
    m_httpManager->post(url, data, headers);
}

void PaymentService::onRequestFinished(const QString &response, bool success, int statusCode)
{
    QJsonDocument doc = QJsonDocument::fromJson(response.toUtf8());
    
    if (!success || statusCode >= 400) {
        emit error("Payment request failed with status: " + QString::number(statusCode));
        return;
    }
    
    if (m_currentRequestType == "createPayment") {
        QJsonObject paymentInfo = doc.object();
        emit paymentCreated(paymentInfo);
    } else if (m_currentRequestType == "getPaymentStatus") {
        QJsonObject obj = doc.object();
        QString status = obj["status"].toString();
        emit paymentStatusReceived(status);
    } else if (m_currentRequestType == "processRefund") {
        QJsonObject obj = doc.object();
        QString paymentId = obj["payment_id"].toString();
        emit refundProcessed(paymentId);
    }
}