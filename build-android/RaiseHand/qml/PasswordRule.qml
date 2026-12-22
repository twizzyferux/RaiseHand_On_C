import QtQuick
import RaiseHand

Column {
    property string mark: ""
    property string caption: ""
    property bool on: false

    width: parent ? Math.max(52, (parent.width - 24) / 4) : 52
    spacing: 4

    Text {
        width: parent.width
        horizontalAlignment: Text.AlignHCenter
        text: mark
        color: on ? Theme.primary : "#8E8798"
        font.family: Theme.fontFamily
        font.pixelSize: Theme.sp(22)
        font.weight: Font.DemiBold
        font.italic: false
        scale: on ? 1 : 0.94
        Behavior on color { ColorAnimation { duration: Theme.anim(220); easing.type: Easing.OutCubic } }
        Behavior on scale { NumberAnimation { duration: Theme.anim(240); easing.type: Easing.OutBack } }
    }
    Text {
        width: parent.width
        horizontalAlignment: Text.AlignHCenter
        text: caption
        color: on ? Theme.primary : "#8E8798"
        font.family: Theme.fontFamily
        font.pixelSize: Theme.sp(13)
        font.italic: false
        Behavior on color { ColorAnimation { duration: Theme.anim(220); easing.type: Easing.OutCubic } }
    }
}
