#ifndef HTTPMANAGER_H
#define HTTPMANAGER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTimer>

class HttpManager : public QObject
{
    Q_OBJECT

public:
    explicit HttpManager(QObject *parent = nullptr);
    ~HttpManager();

    // HTTP methods
    void get(const QString &url, const QMap<QString, QString> &headers = QMap<QString, QString>());
    void post(const QString &url, const QJsonObject &data, const QMap<QString, QString> &headers = QMap<QString, QString>());
    void put(const QString &url, const QJsonObject &data, const QMap<QString, QString> &headers = QMap<QString, QString>());
    void del(const QString &url, const QMap<QString, QString> &headers = QMap<QString, QString>());

signals:
    void requestFinished(const QString &response, bool success, int statusCode);
    void errorOccurred(const QString &error);

private slots:
    void onReplyFinished();

private:
    QNetworkAccessManager *m_networkManager;
    QTimer m_timeoutTimer;
    QNetworkReply *m_currentReply;
};

#endif // HTTPMANAGER_H