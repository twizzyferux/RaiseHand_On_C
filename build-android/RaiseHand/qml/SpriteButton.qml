import QtQuick
import RaiseHand

Item {
    id: root
    property string kind: "student" // student | teacher | next
    property string text: ""
    property real preferredWidth: 340
    property real preferredHeight: 56
    signal clicked()

    implicitWidth: preferredWidth
    implicitHeight: preferredHeight
    scale: ma.pressed ? 0.985 : 1
    Behavior on scale { NumberAnimation { duration: Theme.anim(200); easing.type: Easing.OutCubic } }

    readonly property color labelColor: kind === "teacher" ? Theme.primary : Theme.primaryText

    Rectangle {
        anchors.fill: parent
        radius: height / 2
        color: root.kind === "teacher" ? "#FFFFFF" : Theme.primary
        border.width: root.kind === "teacher" ? 2 : 0
        border.color: Theme.primary
        antialiasing: true
    }

    Text {
        anchors.centerIn: parent
        width: Math.max(0, parent.width - 28)
        z: 2
        horizontalAlignment: Text.AlignHCenter
        elide: Text.ElideRight
        text: root.text
        color: root.labelColor
        font.family: Theme.fontFamily
        font.pixelSize: 17
        font.italic: false
        font.weight: Font.DemiBold
        visible: root.text.length > 0
        renderType: Text.QtRendering
    }

    MouseArea {
        id: ma
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
