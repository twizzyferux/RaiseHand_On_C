import QtQuick
import RaiseHand

Item {
    id: root
    property string caption: ""
    signal backRequested()

    height: 48
    width: parent ? parent.width : 200

    KitIconButton {
        id: backBtn
        anchors.left: parent.left
        anchors.verticalCenter: parent.verticalCenter
        iconName: "back"
        onClicked: root.backRequested()
    }

    Text {
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.verticalCenter: parent.verticalCenter
        width: parent.width - 120
        horizontalAlignment: Text.AlignHCenter
        text: root.caption
        color: Theme.muted
        font.family: Theme.fontFamily
        font.pixelSize: 14
        elide: Text.ElideRight
    }
}
