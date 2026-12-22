import QtQuick
import QtQuick.Controls
import RaiseHand

TextField {
    id: root
    property bool revealed: false

    echoMode: revealed ? TextInput.Normal : TextInput.Password

    function withoutSpaces(value) {
        return value.replace(/\s/g, "")
    }

    Keys.onPressed: function (event) {
        if (event.key === Qt.Key_Space || event.text === " " || event.text === "\u00A0")
            event.accepted = true
    }

    onTextChanged: {
        const clean = withoutSpaces(text)
        if (clean === text)
            return
        const next = withoutSpaces(text.slice(0, cursorPosition)).length
        text = clean
        cursorPosition = next
    }
    color: Theme.ink
    placeholderTextColor: Theme.hint
    font.family: Theme.fontFamily
    font.pixelSize: 16
    font.italic: false
    font.weight: Font.Normal
    verticalAlignment: TextInput.AlignVCenter
    leftPadding: 20
    rightPadding: 48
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

    SmoothImage {
        anchors.right: parent.right
        anchors.rightMargin: 14
        anchors.verticalCenter: parent.verticalCenter
        width: 22; height: 22
        source: Theme.kit(root.revealed ? "eye-off" : "eye", "idle")
        opacity: 0.85
        MouseArea {
            anchors.fill: parent
            anchors.margins: -8
            onClicked: root.revealed = !root.revealed
        }
    }
}
