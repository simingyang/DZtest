import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    signal navigateBack()

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10

        RowLayout {
            Button {
                text: "Back"
                onClicked: navigateBack()
            }
            
            Text {
                text: "Chat"
                font.pixelSize: 20
                Layout.alignment: Qt.AlignVCenter
            }
        }

        ListView {
            id: chatListView
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: chatModel

            delegate: Row {
                anchors.left: message.fromUserId === userModel.userId ? parent.right : parent.left
                anchors.right: message.fromUserId === userModel.userId ? parent.right : undefined
                x: message.fromUserId === userModel.userId ? -10 : 10

                width: chatListView.width * 0.8
                height: childrenRect.height

                Rectangle {
                    width: Math.max(100, messageText.contentWidth + 20)
                    height: messageText.contentHeight + 20
                    color: message.fromUserId === userModel.userId ? "#dcf8c6" : "#ffffff"
                    border.color: "#cccccc"
                    radius: 10

                    Text {
                        id: messageText
                        anchors.centerIn: parent
                        text: "<b>" + message.fromUsername + ":</b> " + message.message
                        width: parent.width - 20
                        wrapMode: Text.Wrap
                    }

                    Text {
                        anchors.bottom: parent.bottom
                        anchors.right: parent.right
                        anchors.margins: 5
                        text: message.timestamp
                        font.pixelSize: 10
                        color: "gray"
                    }
                }
            }

            ScrollBar.vertical: ScrollBar {
                active: true
            }
        }

        RowLayout {
            TextField {
                id: messageInput
                placeholderText: "Type a message..."
                Layout.fillWidth: true
                focus: true

                Keys.onReturnPressed: sendButton.clicked()
            }

            Button {
                id: sendButton
                text: "Send"
                onClicked: {
                    if (messageInput.text.trim() !== "") {
                        // For now, send to a default user - in real app you'd have a selected chat
                        chatService.sendMessage("default_user_id", messageInput.text)
                        
                        // Add the message to the local model as "sent"
                        var messageObj = {
                            id: "temp_" + Date.now(),
                            fromUserId: userModel.userId,
                            fromUsername: userModel.username,
                            toUserId: "default_user_id",
                            message: messageInput.text,
                            timestamp: new Date().toISOString(),
                            isOwnMessage: true,
                            messageType: "direct"
                        }
                        chatModel.addMessage(messageObj)
                        messageInput.text = ""
                    }
                }
            }
        }
    }

    // Connect to chat service signals
    Component.onCompleted: {
        // Connect to chat service
        chatService.connected.connect(function() {
            console.log("Connected to chat server")
        })

        chatService.messageReceived.connect(function(fromUserId, message, timestamp) {
            var messageObj = {
                id: "msg_" + Date.now(),
                fromUserId: fromUserId,
                fromUsername: "Unknown User", // In a real app, you'd look up the username
                toUserId: userModel.userId,
                message: message,
                timestamp: timestamp,
                isOwnMessage: false,
                messageType: "direct"
            }
            chatModel.addMessage(messageObj)
        })

        // Connect to user model to get user info when available
        if (userModel.isLoggedIn) {
            chatService.connectToChatServer(userModel.userId, userModel.token)
        }
    }

    // Handle user login state changes
    Connections {
        target: userModel
        function onIsLoggedInChanged() {
            if (userModel.isLoggedIn) {
                chatService.connectToChatServer(userModel.userId, userModel.token)
            } else {
                chatService.disconnectFromChatServer()
            }
        }
    }
}