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
                    text: "Publish Product"
                    font.pixelSize: 20
                    Layout.alignment: Qt.AlignVCenter
                }
            }

            TextField {
                id: titleField
                placeholderText: "Product Title"
                Layout.fillWidth: true
            }

            TextArea {
                id: descriptionField
                placeholderText: "Product Description"
                Layout.fillWidth: true
                Layout.preferredHeight: 100
            }

            TextField {
                id: priceField
                placeholderText: "Price (¥)"
                inputMethodHints: Qt.ImhFormattedNumbersOnly
                Layout.fillWidth: true
            }

            TextField {
                id: categoryField
                placeholderText: "Category"
                Layout.fillWidth: true
            }

            TextField {
                id: imageUrlField
                placeholderText: "Image URL"
                Layout.fillWidth: true
            }

            Button {
                text: "Publish Product"
                Layout.fillWidth: true
                onClicked: {
                    var productData = {
                        "title": titleField.text,
                        "description": descriptionField.text,
                        "price": parseFloat(priceField.text),
                        "category": categoryField.text,
                        "image_url": imageUrlField.text
                    }
                    
                    productService.createProduct(productData, userModel.token)
                }
            }

            Text {
                id: statusText
                text: ""
                color: "red"
                Layout.alignment: Qt.AlignHCenter
            }
        }
        
        ScrollBar.vertical: ScrollBar {}
    }

    Component.onCompleted: {
        productService.productCreated.connect(function(product) {
            statusText.text = "Product published successfully!"
            // Clear fields
            titleField.text = ""
            descriptionField.text = ""
            priceField.text = ""
            categoryField.text = ""
            imageUrlField.text = ""
        })
        
        productService.error.connect(function(error) {
            statusText.text = "Error: " + error
        })
    }
}