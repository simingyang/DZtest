#ifndef PRODUCTSERVICE_H
#define PRODUCTSERVICE_H

#include <QObject>
#include <QJsonObject>
#include "../network/HttpManager.h"

class ProductService : public QObject
{
    Q_OBJECT

public:
    explicit ProductService(HttpManager *httpManager, QObject *parent = nullptr);

    void getProducts(int page = 1, int limit = 10);
    void getProductById(const QString &id);
    void createProduct(const QJsonObject &productData, const QString &token);
    void updateProduct(const QString &id, const QJsonObject &productData, const QString &token);
    void deleteProduct(const QString &id, const QString &token);

signals:
    void productsReceived(const QJsonArray &products, int total);
    void productReceived(const QJsonObject &product);
    void productCreated(const QJsonObject &product);
    void productUpdated(const QJsonObject &product);
    void productDeleted(const QString &id);
    void error(const QString &error);

private slots:
    void onRequestFinished(const QString &response, bool success, int statusCode);

private:
    HttpManager *m_httpManager;
    QString m_currentRequestType; // To track which request is being processed
};

#endif // PRODUCTSERVICE_H