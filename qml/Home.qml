import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    signal navigateToProductList()
    signal navigateToPublishProduct()
    signal navigateToChat()
    signal navigateToPayment()
    signal logout()

    ColumnLayout {
        anchors.centerIn: parent
        width: 400

        Text {
            text: "Welcome, " + userModel.username + "!"
            font.pixelSize: 24
            Layout.alignment: Qt.AlignHCenter
        }

        Text {
            text: "Home"
            font.pixelSize: 18
            Layout.alignment: Qt.AlignHCenter
        }

        GridLayout {
            columns: 2
            rowSpacing: 20
            columnSpacing: 20

            Button {
                text: "View Products"
                Layout.fillWidth: true
                onClicked: navigateToProductList()
            }

            Button {
                text: "Publish Product"
                Layout.fillWidth: true
                onClicked: navigateToPublishProduct()
            }

            Button {
                text: "Chat"
                Layout.fillWidth: true
                onClicked: navigateToChat()
            }

            Button {
                text: "Payment"
                Layout.fillWidth: true
                onClicked: navigateToPayment()
            }
        }

        Button {
            text: "Logout"
            Layout.fillWidth: true
            palette.button: "red"
            onClicked: logout()
        }
    }
}