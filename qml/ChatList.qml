import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal openChat(int peerId, string title)
    signal logoutRequested()

    property string navTab: "chats"

    Component.onCompleted: App.chat.refreshChats()

    Rectangle {
        anchors.fill: parent
        color: Theme.bg
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // Header like home
        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: 100
            Column {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                anchors.leftMargin: 16
                anchors.rightMargin: 16
                anchors.bottomMargin: 12
                spacing: 2
                Text {
                    text: "Чаты"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 34
                    font.bold: true
                }
                Text {
                    text: App.session.displayName
                    color: Theme.muted
                    font.family: Theme.fontFamily
                    font.pixelSize: 14
                }
            }
            Text {
                anchors.right: parent.right
                anchors.rightMargin: 16
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 18
                text: "Выйти"
                color: Theme.primary
                font.family: Theme.fontFamily
                font.pixelSize: 15
                font.bold: true
                MouseArea {
                    anchors.fill: parent
                    anchors.margins: -8
                    onClicked: root.logoutRequested()
                }
            }
        }

        AppList {
            id: list
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: App.chats
            spacing: 0

            delegate: Item {
                id: row
                width: list.width
                height: 76

                Rectangle {
                    anchors.fill: parent
                    color: tap.containsPress ? "#14000000" : "transparent"
                }

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 12
                    anchors.rightMargin: 12
                    spacing: 12

                    AvatarCircle {
                        seed: model.peerId
                        label: model.title
                        imageSource: model.avatarUrl || ""
                        size: Theme.avatarSize
                    }

                    Column {
                        Layout.fillWidth: true
                        spacing: 2
                        Text {
                            width: parent.width
                            text: model.title
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 17
                            font.weight: Font.DemiBold
                            elide: Text.ElideRight
                        }
                        Text {
                            width: parent.width
                            text: model.lastMessage.length ? model.lastMessage : "Нет сообщений"
                            color: Theme.muted
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                            elide: Text.ElideRight
                        }
                    }

                    Text {
                        text: {
                            var s = model.lastAt || ""
                            if (s.indexOf(" ") >= 0)
                                return s.split(" ")[1].slice(0, 5)
                            return s.slice(11, 16)
                        }
                        color: Theme.hint
                        font.family: Theme.fontFamily
                        font.pixelSize: 12
                    }
                }

                Rectangle {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.leftMargin: 12 + Theme.avatarSize + 12
                    anchors.bottom: parent.bottom
                    height: 1
                    color: Theme.divider
                }

                MouseArea {
                    id: tap
                    anchors.fill: parent
                    onClicked: root.openChat(model.peerId, model.title)
                }
            }
        }

        // Floating liquid nav capsule
        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: 56 + 16 + Theme.homePad
            Rectangle {
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: parent.top
                anchors.topMargin: 4
                width: Math.min(parent.width - 24, 360)
                height: 64
                radius: 32
                color: "#F6F3EE"
                border.color: "#B3FFFFFF"
                border.width: 1

                Row {
                    anchors.centerIn: parent
                    spacing: 4
                    Repeater {
                        model: [
                            { key: "search", label: "Поиск" },
                            { key: "chats", label: "Чаты" },
                            { key: "groups", label: "Группы" },
                            { key: "settings", label: "Ещё" }
                        ]
                        delegate: Item {
                            width: 78
                            height: 52
                            Rectangle {
                                anchors.fill: parent
                                radius: 22
                                color: modelData.key === root.navTab ? "#FFFFFF" : "transparent"
                            }
                            Column {
                                anchors.centerIn: parent
                                spacing: 2
                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: modelData.key === "search" ? "⌕"
                                          : modelData.key === "chats" ? "◉"
                                          : modelData.key === "groups" ? "▦" : "☰"
                                    color: modelData.key === root.navTab ? Theme.primary : Theme.navIdle
                                    font.pixelSize: 16
                                }
                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: modelData.label
                                    color: modelData.key === root.navTab ? Theme.primary : Theme.navIdle
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 11
                                    font.bold: modelData.key === root.navTab
                                }
                            }
                            MouseArea {
                                anchors.fill: parent
                                onClicked: root.navTab = modelData.key
                            }
                        }
                    }
                }
            }
        }
    }

    Text {
        anchors.centerIn: parent
        visible: list.count === 0
        text: "Пока нет диалогов"
        color: Theme.muted
        font.family: Theme.fontFamily
        font.pixelSize: 15
        z: 2
    }
}
