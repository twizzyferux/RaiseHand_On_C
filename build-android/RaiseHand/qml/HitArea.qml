import QtQuick
import RaiseHand

MouseArea {
    id: root
    z: 2
    // только press: на таче hover залипает и строка остаётся подсвеченной
    hoverEnabled: false

    Rectangle {
        anchors.fill: parent
        color: Theme.dark ? "#22FFFFFF" : "#18000000"
        visible: root.pressed
    }
}
