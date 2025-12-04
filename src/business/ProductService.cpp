#include "ProductService.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

ProductService::ProductService(HttpManager *httpManager, QObject *parent)
    : QObject(parent)
    , m_httpManager(httpManager)
{
    connect(m_httpManager, &HttpManager::requestFinished, this, &ProductService::onRequestFinished);
}

void ProductService::getProducts(int page, int limit)
{
    m_currentRequestType = "getProducts";
    QString url = QString("http://localhost:8080/api/products?page=%1&limit=%2").arg(page).arg(limit);
    m_httpManager->get(url);
}

void ProductService::getProductById(const QString &id)
{
    m_currentRequestType = "getProductById";
    QString url = QString("http://localhost:8080/api/products/%1").arg(id);
    m_httpManager->get(url);
}

void ProductService::createProduct(const QJsonObject &productData, const QString &token)
{
    m_currentRequestType = "createProduct";
    QMap<QString, QString> headers;
    headers["Authorization"] = "Bearer " + token;
    m_httpManager->post("http://localhost:8080/api/products", productData, headers);
}

void ProductService::updateProduct(const QString &id, const QJsonObject &productData, const QString &token)
{
    m_currentRequestType = "updateProduct";
    QMap<QString, QString> headers;
    headers["Authorization"] = "Bearer " + token;
    QString url = QString("http://localhost:8080/api/products/%1").arg(id);
    m_httpManager->put(url, productData, headers);
}

void ProductService::deleteProduct(const QString &id, const QString &token)
{
    m_currentRequestType = "deleteProduct";
    QMap<QString, QString> headers;
    headers["Authorization"] = "Bearer " + token;
    QString url = QString("http://localhost:8080/api/products/%1").arg(id);
    m_httpManager->del(url, headers);
}

void ProductService::onRequestFinished(const QString &response, bool success, int statusCode)
{
    QJsonDocument doc = QJsonDocument::fromJson(response.toUtf8());
    
    if (!success || statusCode >= 400) {
        emit error("Request failed with status: " + QString::number(statusCode));
        return;
    }
    
    if (m_currentRequestType == "getProducts") {
        QJsonObject obj = doc.object();
        QJsonArray products = obj["products"].toArray();
        int total = obj["total"].toInt();
        emit productsReceived(products, total);
    } else if (m_currentRequestType == "getProductById") {
        QJsonObject product = doc.object();
        emit productReceived(product);
    } else if (m_currentRequestType == "createProduct") {
        QJsonObject product = doc.object();
        emit productCreated(product);
    } else if (m_currentRequestType == "updateProduct") {
        QJsonObject product = doc.object();
        emit productUpdated(product);
    } else if (m_currentRequestType == "deleteProduct") {
        // Extract product ID from URL or response
        emit productDeleted("unknown"); // In a real implementation, you'd extract the ID properly
    }
}