import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    signal navigateBack()
    signal navigateToProductDetail(string productId)

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10

        RowLayout {
            Layout.fillWidth: true
            
            Button {
                text: "Back"
                onClicked: navigateBack()
            }
            
            Text {
                text: "Products"
                font.pixelSize: 20
                Layout.alignment: Qt.AlignVCenter
            }
        }

        ListView {
            id: productListView
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: productModel

            delegate: Rectangle {
                width: productListView.width
                height: 80
                color: index % 2 ? "#f0f0f0" : "#ffffff"
                border.color: "#cccccc"
                border.width: 1
                radius: 5
                margin: 2

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 10

                    Image {
                        source: imageUrl
                        width: 60
                        height: 60
                        fillMode: Image.PreserveAspectFit
                        Layout.preferredWidth: 60
                        Layout.preferredHeight: 60
                    }

                    ColumnLayout {
                        Layout.fillWidth: true

                        Text {
                            text: title
                            font.bold: true
                            font.pixelSize: 16
                        }

                        Text {
                            text: description
                            font.pixelSize: 12
                            elide: Text.ElideRight
                            maximumLineCount: 2
                        }

                        Text {
                            text: "¥" + price
                            font.pixelSize: 14
                            color: "red"
                            font.bold: true
                        }
                    }

                    Button {
                        text: "View"
                        onClicked: navigateToProductDetail(id)
                    }
                }
            }

            ScrollBar.vertical: ScrollBar {}
        }
    }

    Component.onCompleted: {
        // Load products when the page is shown
        productService.getProducts()
        
        // Connect to product service signals
        productService.productsReceived.connect(function(products, total) {
            // Clear existing products
            productModel.clear()
            
            // Add new products
            for (var i = 0; i < products.length; i++) {
                var product = products[i]
                var productObj = {
                    id: product.id,
                    title: product.title,
                    description: product.description,
                    price: product.price,
                    imageUrl: product.image_url || "",
                    sellerId: product.seller_id,
                    sellerName: product.seller_name,
                    category: product.category,
                    createdAt: product.created_at
                }
                productModel.addProduct(productObj)
            }
        })
    }
}