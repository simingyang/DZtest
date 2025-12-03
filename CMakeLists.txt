cmake_minimum_required(VERSION 3.16)
project(QmlClientApp VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick Network WebSockets)

qt_standard_project_setup()

qt_add_executable(appClient
    src/main.cpp
    src/network/HttpManager.cpp
    src/network/WebSocketManager.cpp
    src/business/AuthService.cpp
    src/business/ProductService.cpp
    src/business/PaymentService.cpp
    src/business/ChatService.cpp
    src/models/UserModel.cpp
    src/models/ProductModel.cpp
    src/models/ChatModel.cpp
)

qt_add_qml_module(appClient
    URI ClientApp
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/Login.qml
        qml/Register.qml
        qml/ForgotPassword.qml
        qml/Home.qml
        qml/ProductList.qml
        qml/PublishProduct.qml
        qml/Chat.qml
        qml/Payment.qml
)

set_target_properties(appClient PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appClient
    Qt6::Core
    Qt6::Quick
    Qt6::Network
    Qt6::WebSockets
)