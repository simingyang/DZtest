import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: window
    width: 800
    height: 600
    visible: true
    title: qsTr("QML Client App")

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: loginPage
    }

    Component {
        id: loginPage
        Login {
            onNavigateToRegister: stackView.push(registerPage)
            onNavigateToForgotPassword: stackView.push(forgotPasswordPage)
            onLoginSuccess: {
                // Navigate to home after successful login
                stackView.push(homePage)
            }
        }
    }

    Component {
        id: registerPage
        Register {
            onNavigateToLogin: stackView.pop()
        }
    }

    Component {
        id: forgotPasswordPage
        ForgotPassword {
            onNavigateToLogin: stackView.pop()
        }
    }

    Component {
        id: homePage
        Home {
            onNavigateToProductList: stackView.push(productListPage)
            onNavigateToPublishProduct: stackView.push(publishProductPage)
            onNavigateToChat: stackView.push(chatPage)
            onNavigateToPayment: stackView.push(paymentPage)
            onLogout: {
                authService.logout()
                stackView.pop()
            }
        }
    }

    Component {
        id: productListPage
        ProductList {
            onNavigateBack: stackView.pop()
            onNavigateToProductDetail: {} // Implementation would go here
        }
    }

    Component {
        id: publishProductPage
        PublishProduct {
            onNavigateBack: stackView.pop()
        }
    }

    Component {
        id: chatPage
        Chat {
            onNavigateBack: stackView.pop()
        }
    }

    Component {
        id: paymentPage
        Payment {
            onNavigateBack: stackView.pop()
        }
    }
}