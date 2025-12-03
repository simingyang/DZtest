import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    signal navigateBack()

    Flickable {
        anchors.fill: parent
        anchors.margins: 10
        contentHeight: contentColumn.height
        
        ColumnLayout {
            id: contentColumn
            width: parent.width

            RowLayout {
                Button {
                    text: "Back"
                    onClicked: navigateBack()
                }
                
                Text {
                    text: "Payment"
                    font.pixelSize: 20
                    Layout.alignment: Qt.AlignVCenter
                }
            }

            Text {
                text: "Enter Payment Details"
                font.pixelSize: 16
                Layout.alignment: Qt.AlignHCenter
            }

            TextField {
                id: amountField
                placeholderText: "Amount (¥)"
                inputMethodHints: Qt.ImhFormattedNumbersOnly
                Layout.fillWidth: true
            }

            TextField {
                id: productIdField
                placeholderText: "Product ID"
                Layout.fillWidth: true
            }

            TextField {
                id: paymentMethodField
                placeholderText: "Payment Method (e.g., credit_card, alipay, wechat)"
                Layout.fillWidth: true
            }

            Button {
                text: "Process Payment"
                Layout.fillWidth: true
                onClicked: {
                    var paymentData = {
                        "amount": parseFloat(amountField.text),
                        "product_id": productIdField.text,
                        "payment_method": paymentMethodField.text
                    }
                    
                    paymentService.createPayment(paymentData, userModel.token)
                }
            }

            Text {
                id: statusText
                text: ""
                color: "red"
                Layout.alignment: Qt.AlignHCenter
            }

            Text {
                text: "Payment Status:"
                font.pixelSize: 14
                Layout.alignment: Qt.AlignHCenter
            }

            Text {
                id: paymentStatusText
                text: "No payment processed yet"
                font.pixelSize: 12
                Layout.alignment: Qt.AlignHCenter
            }
        }
        
        ScrollBar.vertical: ScrollBar {}
    }

    Component.onCompleted: {
        paymentService.paymentCreated.connect(function(paymentInfo) {
            statusText.text = "Payment created successfully!"
            var paymentId = paymentInfo.id
            // Get payment status after creation
            paymentService.getPaymentStatus(paymentId, userModel.token)
        })
        
        paymentService.paymentStatusReceived.connect(function(status) {
            paymentStatusText.text = "Status: " + status
        })
        
        paymentService.error.connect(function(error) {
            statusText.text = "Error: " + error
        })
    }
}