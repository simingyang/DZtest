#ifndef PAYMENTSERVICE_H
#define PAYMENTSERVICE_H

#include <QObject>
#include <QJsonObject>
#include "../network/HttpManager.h"

class PaymentService : public QObject
{
    Q_OBJECT

public:
    explicit PaymentService(HttpManager *httpManager, QObject *parent = nullptr);

    void createPayment(const QJsonObject &paymentData, const QString &token);
    void getPaymentStatus(const QString &paymentId, const QString &token);
    void processRefund(const QString &paymentId, const QString &token);

signals:
    void paymentCreated(const QJsonObject &paymentInfo);
    void paymentStatusReceived(const QString &status);
    void refundProcessed(const QString &paymentId);
    void error(const QString &error);

private slots:
    void onRequestFinished(const QString &response, bool success, int statusCode);

private:
    HttpManager *m_httpManager;
    QString m_currentRequestType;
};

#endif // PAYMENTSERVICE_H