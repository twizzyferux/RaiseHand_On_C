import QtQuick
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal openChat(int peerId, string title)
    signal newChatRequested()
    signal backRequested()

    Component.onCompleted: App.chat.refreshGroups()

    function shortTime(s) {
        s = s || ""
        if (s.indexOf(" ") >= 0) return s.split(" ")[1].slice(0, 5)
        if (s.length > 10) return s.slice(11, 16)
        return s
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        Item {
            Layout.fillWidth: true
            visible: !PcBuild
            Layout.preferredHeight: PcBuild ? 0 : 108
            Text {
                id: groupsTitle
                anchors.left: parent.left
                anchors.bottom: parent.bottom
                anchors.leftMargin: 16
                anchors.bottomMargin: 10
                anchors.right: groupsWait.left
                anchors.rightMargin: 8
                text: I18n.t("groups")
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 34
                font.bold: true
                font.italic: false
                elide: Text.ElideRight
            }
            NetWait {
                id: groupsWait
                anchors.right: groupsPlus.left
                anchors.rightMargin: 8
                anchors.verticalCenter: groupsTitle.verticalCenter
            }
            KitIconButton {
                id: groupsPlus
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                anchors.rightMargin: 16
                anchors.bottomMargin: 8
                width: 48; height: 48
                iconName: "plus"
                filled: true
                iconSize: 20
                onClicked: root.newChatRequested()
            }
        }

        Item {
            visible: PcBuild
            Layout.fillWidth: true
            Layout.preferredHeight: PcBuild ? 44 : 0
            Text {
                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.verticalCenter: parent.verticalCenter
                text: "Новая группа"
                color: Theme.primary
                font.family: Theme.fontFamily
                font.pixelSize: 15
                font.weight: Font.DemiBold
            }
            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: root.newChatRequested()
            }
        }

        AppList {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            bottomMargin: PcBuild ? 12 : 150
            model: App.groups
            delegate: Item {
                id: grow
                width: ListView.view.width
                height: PcBuild ? 72 : 84
                property real press: 0
                property real arrive: 1
                opacity: 1
                transform: Scale {
                    origin.x: grow.width / 2
                    origin.y: grow.height / 2
                    xScale: 1 - grow.press * 0.012
                    yScale: 1 - grow.press * 0.012
                }
                Behavior on press {
                    NumberAnimation { duration: Theme.anim(220); easing.type: Easing.OutCubic }
                }
                Rectangle {
                    anchors.fill: parent
                    anchors.leftMargin: PcBuild ? 6 : 10
                    anchors.rightMargin: PcBuild ? 6 : 10
                    anchors.topMargin: PcBuild ? 1 : 4
                    anchors.bottomMargin: PcBuild ? 1 : 4
                    radius: PcBuild ? 12 : 20
                    color: (PcBuild && App.chat.activeIsGroup && App.chat.activeGroupId === model.groupId)
                           ? Theme.primarySoft : Theme.card
                }
                MouseArea {
                    anchors.fill: parent
                    acceptedButtons: Qt.LeftButton | Qt.RightButton
                    onPressed: grow.press = 1
                    onReleased: grow.press = 0
                    onCanceled: grow.press = 0
                    onClicked: (mouse) => {
                        const gid = model.groupId
                        const title = model.title
                        // Откладываем, чтобы модель не сбросилась прямо внутри обработчика клика
                        Qt.callLater(() => {
                            App.chat.openGroup(gid, title)
                            root.openChat(gid, title)
                        })
                    }
                }
                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: PcBuild ? 14 : 22
                    anchors.rightMargin: PcBuild ? 14 : 22
                    anchors.topMargin: PcBuild ? 8 : 12
                    anchors.bottomMargin: PcBuild ? 8 : 12
                    spacing: 12
                    AvatarCircle {
                        seed: model.seed
                        label: model.title
                        imageSource: model.avatarUrl || ""
                        size: PcBuild ? 46 : Theme.avatarSize
                    }
                    Column {
                        Layout.fillWidth: true
                        spacing: 3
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
                            text: model.preview.length ? model.preview : "Нет сообщений"
                            color: Theme.muted
                            font.family: Theme.fontFamily
                            font.pixelSize: PcBuild ? 14 : 15
                            elide: Text.ElideRight
                        }
                    }
                    Column {
                        spacing: 6
                        Layout.alignment: Qt.AlignRight
                        Text {
                            anchors.right: parent.right
                            text: root.shortTime(model.lastAt)
                            color: Theme.hint
                            font.pixelSize: 12
                        }
                        Rectangle {
                            visible: model.unread > 0
                            anchors.right: parent.right
                            width: 22; height: 22; radius: 11
                            color: Theme.badge
                            Text {
                                anchors.centerIn: parent
                                text: model.unread
                                color: "white"
                                font.pixelSize: 11
                                font.bold: true
                            }
                        }
                        Text {
                            anchors.right: parent.right
                            text: model.members + " уч."
                            color: Theme.hint
                            font.pixelSize: 11
                        }
                    }
                }
            }
        }
    }
}
