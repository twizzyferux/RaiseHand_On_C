import QtQuick
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    property string title: ""
    property string subtitle: ""
    property bool showBack: true
    signal backRequested()

    readonly property real topInset: Qt.platform.os === "android" ? Math.max(Theme.safeTop, 48) : 0
    readonly property real barHeight: topInset + 52
    implicitHeight: barHeight
    height: barHeight
    width: parent ? parent.width : 200

    RowLayout {
        anchors.fill: parent
        anchors.topMargin: root.topInset
        spacing: 12

        KitIconButton {
            visible: root.showBack
            iconName: "back"
            onClicked: root.backRequested()
        }

        Column {
            Layout.fillWidth: true
            spacing: 1
            Text {
                width: parent.width
                text: root.title
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 22
                font.italic: false
                font.weight: Font.DemiBold
                elide: Text.ElideRight
            }
            Text {
                visible: root.subtitle.length > 0
                width: parent.width
                text: root.subtitle
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 13
                font.italic: false
                elide: Text.ElideRight
            }
        }
        NetWait {
            Layout.alignment: Qt.AlignVCenter
        }
    }
}
