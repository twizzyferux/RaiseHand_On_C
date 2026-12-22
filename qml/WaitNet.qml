import QtQuick
import RaiseHand

// «Ожидание сети»: тёмно-серый круг и светлая точка со затухающим следом.
Item {
    id: root
    visible: !App.online
    width: visible ? implicitWidth : 0
    height: visible ? implicitHeight : 0
    implicitWidth: line.implicitWidth
    implicitHeight: 22

    Row {
        id: line
        anchors.verticalCenter: parent.verticalCenter
        spacing: 6

        Item {
            id: orbit
            width: 18
            height: 18
            anchors.verticalCenter: parent.verticalCenter
            property real angle: 0

            NumberAnimation on angle {
                from: 0
                to: 360
                duration: 1400
                loops: Animation.Infinite
                running: root.visible && Theme.anim(1) > 0
            }

            Rectangle {
                anchors.fill: parent
                radius: 9
                color: "#4A4752"
            }

            Repeater {
                model: 7
                delegate: Rectangle {
                    required property int index
                    property real turn: (orbit.angle - index * 28) * Math.PI / 180
                    width: index === 0 ? 4.4 : 2.6
                    height: width
                    radius: width / 2
                    color: "#E7E4ED"
                    opacity: Math.max(0.06, 1 - index * 0.15)
                    x: 9 + Math.cos(turn) * 5 - width / 2
                    y: 9 + Math.sin(turn) * 5 - height / 2
                }
            }
        }

        Text {
            anchors.verticalCenter: parent.verticalCenter
            text: "ожидание сети"
            color: Theme.muted
            font.family: Theme.fontFamily
            font.pixelSize: 13
            font.weight: Font.Medium
            font.italic: false
        }
    }
}
