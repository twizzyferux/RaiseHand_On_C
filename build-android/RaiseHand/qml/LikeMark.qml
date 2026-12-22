import QtQuick
import QtQuick.Effects
import RaiseHand

Item {
    id: root
    property color tint: Theme.primary
    property bool filled: false
    width: 18
    height: 18

    SmoothImage {
        id: glyph
        anchors.fill: parent
        visible: false
        source: Theme.kit(root.filled ? "heart-filled" : "heart", "onaccent")
        sourceSize.width: 64
        sourceSize.height: 64
        asynchronous: false
    }
    MultiEffect {
        anchors.fill: parent
        source: glyph
        colorization: 1.0
        colorizationColor: root.tint
    }
}
