import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    signal navigateToLogin()

    ColumnLayout {
        anchors.centerIn: parent
        width: 300

        Text {
            text: "Forgot Password"
            font.pixelSize: 24
            Layout.alignment: Qt.AlignHCenter
        }

        Text {
            text: "Enter your email to reset your password"
            Layout.alignment: Qt.AlignHCenter
            wrapMode: Text.Wrap
        }

        TextField {
            id: emailField
            placeholderText: "Email"
            Layout.fillWidth: true
        }

        Button {
            text: "Send Reset Link"
            Layout.fillWidth: true
            onClicked: {
                authService.forgotPassword(emailField.text)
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

    // Handle password reset request success/failure from C++
    Component.onCompleted: {
        authService.forgotPasswordSuccess.connect(function() {
            statusText.text = "Password reset link sent! Check your email."
        })

        authService.forgotPasswordFailed.connect(function(error) {
            statusText.text = "Password reset failed: " + error
        })
    }
}