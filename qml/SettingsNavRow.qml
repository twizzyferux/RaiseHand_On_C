import QtQuick
import RaiseHand

Item {
    id: root
    property string title: ""
    property string hint: ""
    property bool showDivider: true
    signal clicked()

    width: {
        if (!parent)
            return 320
        const l = parent.leftPadding || 0
        const r = parent.rightPadding || 0
        return Math.max(0, parent.width - l - r)
    }
    height: Math.max(52, col.implicitHeight + 18)

    Column {
        id: col
        anchors.left: parent.left
        anchors.right: chevron.left
        anchors.leftMargin: 16
        anchors.rightMargin: 8
        anchors.verticalCenter: parent.verticalCenter
        spacing: 2
        Text {
            width: parent.width
            text: root.title
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: 15
            font.italic: false
            wrapMode: Text.WordWrap
        }
        Text {
            visible: root.hint.length > 0
            width: parent.width
            text: root.hint
            color: Theme.muted
            font.family: Theme.fontFamily
            font.pixelSize: 12
            font.italic: false
            wrapMode: Text.WordWrap
        }
    }

    Item {
        id: chevron
        anchors.right: parent.right
        anchors.rightMargin: 16
        anchors.verticalCenter: parent.verticalCenter
        width: 16
        height: 16
        SmoothImage {
            anchors.fill: parent
            source: Theme.kit("back", "idle")
            rotation: 180
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: root.clicked()
    }

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.leftMargin: 16
        anchors.bottom: parent.bottom
        height: 1
        color: Theme.divider
        visible: root.showDivider
    }
}
