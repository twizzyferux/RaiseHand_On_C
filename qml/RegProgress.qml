import QtQuick
import RaiseHand

Item {
    id: root
    property real progress: 0.2 // 0..1
    property real shown: 0
    height: 6
    width: parent ? parent.width : 200

    Behavior on shown {
        NumberAnimation {
            duration: Theme.anim(1100)
            easing.type: Easing.InOutCubic
        }
    }

    Component.onCompleted: shown = progress
    onProgressChanged: shown = progress

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        height: 3
        radius: 2
        color: "#D8D2E8"
    }
    Rectangle {
        anchors.left: parent.left
        anchors.verticalCenter: parent.verticalCenter
        height: 5
        radius: 3
        width: parent.width * Math.min(1, Math.max(0, root.shown))
        color: Theme.primary
    }
}
