#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QtQml>

// Network layer
#include "network/HttpManager.h"
#include "network/WebSocketManager.h"

// Business layer
#include "business/AuthService.h"
#include "business/ProductService.h"
#include "business/PaymentService.h"
#include "business/ChatService.h"

// Models
#include "models/UserModel.h"
#include "models/ProductModel.h"
#include "models/ChatModel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // Initialize network managers
    HttpManager httpManager;
    WebSocketManager webSocketManager;

    // Initialize business services
    AuthService authService(&httpManager);
    ProductService productService(&httpManager);
    PaymentService paymentService(&httpManager);
    ChatService chatService(&webSocketManager);

    // Initialize models
    UserModel userModel;
    ProductModel productModel;
    ChatModel chatModel;

    QQmlApplicationEngine engine;

    // Register C++ objects with QML
    engine.rootContext()->setContextProperty("authService", &authService);
    engine.rootContext()->setContextProperty("productService", &productService);
    engine.rootContext()->setContextProperty("paymentService", &paymentService);
    engine.rootContext()->setContextProperty("chatService", &chatService);
    
    engine.rootContext()->setContextProperty("userModel", &userModel);
    engine.rootContext()->setContextProperty("productModel", &productModel);
    engine.rootContext()->setContextProperty("chatModel", &chatModel);

    const QUrl url(u"qrc:/ClientApp/qml/Main.qml"_qs);
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}