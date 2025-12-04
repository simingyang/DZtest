import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    signal navigateToRegister()
    signal navigateToForgotPassword()
    signal loginSuccess()

    ColumnLayout {
        anchors.centerIn: parent
        width: 300

        Text {
            text: "Login"
            font.pixelSize: 24
            Layout.alignment: Qt.AlignHCenter
        }

        TextField {
            id: usernameField
            placeholderText: "Username"
            Layout.fillWidth: true
        }

        TextField {
            id: passwordField
            placeholderText: "Password"
            echoMode: TextInput.Password
            Layout.fillWidth: true
        }

        Button {
            text: "Login"
            Layout.fillWidth: true
            onClicked: {
                authService.login(usernameField.text, passwordField.text)
            }
        }

        Button {
            text: "Register"
            Layout.fillWidth: true
            onClicked: navigateToRegister()
        }

        Button {
            text: "Forgot Password?"
            Layout.fillWidth: true
            onClicked: navigateToForgotPassword()
        }

        Text {
            id: statusText
            text: ""
            color: "red"
            Layout.alignment: Qt.AlignHCenter
        }
    }

    // Handle login success/failure from C++
    Component.onCompleted: {
        authService.loginSuccess.connect(function(token, user) {
            // Update user model with login info
            userModel.token = token
            userModel.userId = user.id
            userModel.username = user.username
            userModel.email = user.email
            userModel.isLoggedIn = true
            statusText.text = "Login successful!"
            loginSuccess()
        })

        authService.loginFailed.connect(function(error) {
            statusText.text = "Login failed: " + error
        })
    }
}