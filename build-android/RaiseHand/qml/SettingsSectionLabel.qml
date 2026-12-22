import QtQuick
import RaiseHand

Text {
    property string label: ""
    text: label
    color: Theme.muted
    font.family: Theme.fontFamily
    font.pixelSize: 13
    font.weight: Font.DemiBold
    font.italic: false
    leftPadding: 0
    topPadding: 4
    bottomPadding: 2
}
