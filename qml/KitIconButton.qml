import QtQuick
import RaiseHand

Item {
    id: root
    property string iconName: "back"
    property string variant: ""
    property bool filled: false
    property real iconSize: 22
    property Item backdrop: null
    property bool chrome: false
    signal clicked()

    property string accessibleName: ""

    width: 48
    height: 48
    Accessible.role: Accessible.Button
    Accessible.name: accessibleName.length ? accessibleName : iconName
    opacity: enabled ? 1 : 0.35

    LiquidGlass {
        anchors.fill: parent
        glassRadius: width / 2
        accent: root.filled
        elevated: false
        chrome: root.chrome
        glossOpacity: 0
        backdrop: root.backdrop
        blurAmount: root.chrome ? 0.92 : 0.65
    }

    AccentGlyph {
        visible: !root.filled
        anchors.centerIn: parent
        z: 2
        width: root.iconSize
        height: root.iconSize
        name: root.iconName
        mask: "idle"
        tint: Theme.primary
        scale: ma.pressed && root.enabled ? 0.9 : 1
        Behavior on scale { NumberAnimation { duration: Theme.anim(180); easing.type: Easing.OutCubic } }
    }

    SmoothImage {
        visible: root.filled
        anchors.centerIn: parent
        z: 2
        width: root.iconSize
        height: root.iconSize
        source: Theme.kit(root.iconName, "onaccent")
        scale: ma.pressed && root.enabled ? 0.9 : 1
        Behavior on scale { NumberAnimation { duration: Theme.anim(180); easing.type: Easing.OutCubic } }
    }

    MouseArea {
        id: ma
        z: 10
        anchors.fill: parent
        enabled: root.enabled
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
