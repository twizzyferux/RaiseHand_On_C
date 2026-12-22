import QtQuick
import QtQuick.Controls
import RaiseHand

TextField {
    id: root

    color: Theme.ink
    placeholderTextColor: Theme.hint
    font.family: Theme.fontFamily
    font.pixelSize: 16
    font.italic: false
    font.weight: Font.Normal
    // Qt Controls на Windows иначе «роняет» текст вниз
    verticalAlignment: TextInput.AlignVCenter
    leftPadding: 20
    rightPadding: 20
    topPadding: 0
    bottomPadding: 0
    padding: 0
    selectByMouse: true
    background: Rectangle {
        radius: Theme.radiusField
        color: Theme.fieldBg
        border.width: root.activeFocus ? 1.5 : 0
        border.color: Theme.primary
    }
}
