import QtQuick
import RaiseHand

// Справа от заголовка, когда нет интернета.
Row {
    id: root
    visible: !App.online
    spacing: 8
    height: visible ? 22 : 0
    width: visible ? implicitWidth : 0

    Item {
        width: 18
        height: 18
        anchors.verticalCenter: parent.verticalCenter

        Rectangle {
            anchors.fill: parent
            radius: 9
            color: Theme.dark ? "#3A3944" : "#6A6670"
        }

        Item {
            id: rotor
            anchors.fill: parent
            anchors.margins: 2

            Repeater {
                model: 7
                Rectangle {
                    required property int index
                    readonly property real ang: -index * 0.55
                    readonly property real dot: index === 0 ? 4.6 : 3
                    width: dot
                    height: dot
                    radius: dot / 2
                    color: "#F7F4FB"
                    opacity: Math.max(0.08, 1 - index * 0.15)
                    x: rotor.width / 2 + Math.cos(ang) * 4.1 - width / 2
                    y: rotor.height / 2 + Math.sin(ang) * 4.1 - height / 2
                }
            }

            RotationAnimation on rotation {
                from: 0
                to: 360
                duration: Theme.reduceMotion ? 1 : Theme.anim(1100)
                loops: Animation.Infinite
                running: root.visible && !Theme.reduceMotion
            }
        }
    }

    Text {
        text: "ожидание сети"
        color: Theme.muted
        font.family: Theme.fontFamily
        font.pixelSize: 13
        font.weight: Font.DemiBold
        font.italic: false
        anchors.verticalCenter: parent.verticalCenter
    }
}
