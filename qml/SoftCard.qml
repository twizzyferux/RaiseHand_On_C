import QtQuick
import RaiseHand

Item {
    id: root
    property real cardRadius: Theme.radiusCard
    property bool elevated: true
    property bool liquid: false
    property bool chrome: false
    property bool accent: false
    property Item backdrop: null
    property color color: Theme.card
    property alias border: solid.border
    property alias radius: solid.radius

    LiquidGlass {
        anchors.fill: parent
        visible: root.liquid
        glassRadius: root.cardRadius
        elevated: root.elevated && !root.chrome
        chrome: root.chrome
        accent: root.accent
        blurAmount: root.chrome ? 0.92 : 0.32
        backdrop: root.backdrop
    }

    Rectangle {
        id: solid
        anchors.fill: parent
        visible: !root.liquid
        radius: root.cardRadius
        color: root.color
        border.width: Theme.dark ? 1 : 1
        border.color: Theme.dark ? Theme.stroke : "#EDE8E0"
        antialiasing: true

        Rectangle {
            z: -1
            anchors.fill: parent
            anchors.topMargin: 2
            radius: solid.radius
            color: Theme.shadowSoft
            visible: root.elevated && !Theme.dark
            opacity: 0.85
        }
    }
}
