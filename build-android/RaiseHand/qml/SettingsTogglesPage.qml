import QtQuick
import RaiseHand

Item {
    id: root
    property string title: ""
    property var items: []
    signal backRequested()

    Rectangle { anchors.fill: parent; color: PcBuild ? "transparent" : Theme.bg }

    PageHeader {
        id: header
        showBack: !PcBuild
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.leftMargin: Theme.pagePadding
        anchors.rightMargin: Theme.pagePadding
        anchors.topMargin: Theme.safeTop
        title: root.title
        onBackRequested: root.backRequested()
    }

    Flickable {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: header.bottom
        anchors.bottom: parent.bottom
        anchors.topMargin: 12
        contentWidth: width
        contentHeight: card.height + 40
        clip: true

        SoftCard {
            id: card
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.leftMargin: 16
            anchors.rightMargin: 16
            height: col.implicitHeight + 16
            cardRadius: 18

            Column {
                id: col
                width: parent.width
                anchors.verticalCenter: parent.verticalCenter

                Repeater {
                    model: root.items
                    delegate: Item {
                        width: col.width
                        height: 52

                        Text {
                            anchors.left: parent.left
                            anchors.leftMargin: 16
                            anchors.right: toggle.left
                            anchors.rightMargin: 12
                            anchors.verticalCenter: parent.verticalCenter
                            text: modelData.t
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                            font.italic: false
                            elide: Text.ElideRight
                        }

                        Rectangle {
                            id: toggle
                            anchors.right: parent.right
                            anchors.rightMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            width: 44; height: 26; radius: 13
                            color: App.prefs.getBool(modelData.k) ? Theme.primary : Theme.stroke
                            Rectangle {
                                width: 20; height: 20; radius: 10
                                color: "white"
                                anchors.verticalCenter: parent.verticalCenter
                                x: App.prefs.getBool(modelData.k) ? 22 : 3
                                Behavior on x { NumberAnimation { duration: 120 } }
                            }
                            MouseArea {
                                anchors.fill: parent
                                onClicked: App.prefs.toggleKey(modelData.k)
                            }
                        }

                        Rectangle {
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.leftMargin: 16
                            anchors.bottom: parent.bottom
                            height: 1
                            color: Theme.divider
                            visible: index < root.items.length - 1
                        }
                    }
                }
            }
        }
    }

    Connections {
        target: App.prefs
        function onChanged() { root.items = root.items.slice(0) }
    }
}
