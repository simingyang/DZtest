import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    signal navigateToLogin()

    ColumnLayout {
        anchors.centerIn: parent
        width: 300

        Text {
            text: "Register"
            font.pixelSize: 24
            Layout.alignment: Qt.AlignHCenter
        }

        TextField {
            id: usernameField
            placeholderText: "Username"
            Layout.fillWidth: true
        }

        TextField {
            id: emailField
            placeholderText: "Email"
            Layout.fillWidth: true
        }

        TextField {
            id: passwordField
            placeholderText: "Password"
            echoMode: TextInput.Password
            Layout.fillWidth: true
        }

        Button {
            text: "Register"
            Layout.fillWidth: true
            onClicked: {
                authService.registerUser(usernameField.text, emailField.text, passwordField.text)
            }
        }

        Button {
            text: "Back to Login"
            Layout.fillWidth: true
            onClicked: navigateToLogin()
        }

        Text {
            id: statusText
            text: ""
            color: "red"
            Layout.alignment: Qt.AlignHCenter
        }
    }

    // Handle registration success/failure from C++
    Component.onCompleted: {
        authService.registerSuccess.connect(function() {
            statusText.text = "Registration successful! Please login."
        })

        authService.registerFailed.connect(function(error) {
            statusText.text = "Registration failed: " + error
        })
    }
}