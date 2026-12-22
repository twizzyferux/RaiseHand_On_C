import QtQuick
import QtQuick.Layouts

Flickable {
    id: root
    property var names: []
    signal picked(string name)

    visible: names.length > 0
    implicitHeight: visible ? Math.min(column.implicitHeight, 240) : 0
    contentHeight: column.implicitHeight
    contentWidth: width
    clip: true
    boundsBehavior: Flickable.StopAtBounds
    flickableDirection: Flickable.VerticalFlick
    interactive: contentHeight > height + 1

    Rectangle {
        anchors.fill: parent
        radius: 16
        color: Theme.card
        border.width: 1
        border.color: Theme.stroke
    }

    Column {
        id: column
        width: root.width

        Repeater {
            model: root.names
            delegate: Item {
                required property int index
                required property string modelData
                width: column.width
                height: 48

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.leftMargin: 16
                    anchors.rightMargin: 16
                    text: modelData
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    elide: Text.ElideRight
                }

                Rectangle {
                    visible: index < root.names.length - 1
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    anchors.leftMargin: 16
                    height: 1
                    color: Theme.stroke
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: root.picked(modelData)
                }
            }
        }
    }
}
