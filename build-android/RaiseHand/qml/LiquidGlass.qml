import QtQuick
import QtQuick.Effects
import RaiseHand

/*
  Только skill-glass: blur фона + тонкий tint + плоский rim.
  Без тени: тёмная полоса под капсулой читалась как объём.
*/
Item {
    id: root

    property real glassRadius: 22
    property bool accent: false
    property bool elevated: true
    // навбар: чуть плотнее frost, чтобы читался на белых карточках
    property bool chrome: false
    property Item backdrop: null
    property real blurAmount: 0.32
    property real glossOpacity: 0.0

    readonly property bool _dark: Theme.dark
    readonly property bool _hasBlur: backdrop !== null && width > 2 && height > 2
    readonly property real _tintA: {
        if (accent)
            return _hasBlur ? 0.82 : 0.9
        if (_hasBlur)
            return _dark ? (chrome ? 0.62 : 0.14) : (chrome ? 0.74 : 0.28)
        return _dark ? (chrome ? 0.66 : 0.55) : (chrome ? 0.84 : 0.78)
    }
    readonly property color _tint: accent
        ? Qt.rgba(Theme.primary.r, Theme.primary.g, Theme.primary.b, _tintA)
        : (_dark ? Qt.rgba(0.18, 0.17, 0.24, _tintA)
                 : Qt.rgba(1.0, 1.0, 1.0, _tintA))
    readonly property color _rim: {
        if (accent)
            return _dark ? Qt.rgba(1, 1, 1, 0.18) : "#66FFFFFF"
        if (chrome)
            return _dark ? "#24FFFFFF" : "#4AD5D0C8"
        return _dark ? Qt.rgba(1, 1, 1, 0.10) : "#B3FFFFFF"
    }

    function refreshBackdrop() {
        if (!backdrop || width <= 0 || height <= 0)
            return
        const r = backdrop.mapFromItem(root, 0, 0, width, height)
        backdropSrc.sourceRect = Qt.rect(r.x, r.y, Math.max(1, r.width), Math.max(1, r.height))
        backdropSrc.scheduleUpdate()
    }

    ShaderEffectSource {
        id: backdropSrc
        visible: false
        live: false
        hideSource: false
        smooth: true
        sourceItem: root.backdrop
    }

    ShaderEffectSource {
        id: maskSrc
        visible: false
        sourceItem: maskRect
        live: true
        smooth: true
    }

    Rectangle {
        id: maskRect
        width: root.width
        height: root.height
        radius: root.glassRadius
        color: "white"
        visible: false
    }

    MultiEffect {
        anchors.fill: parent
        visible: root._hasBlur
        source: backdropSrc
        blurEnabled: true
        blur: root.blurAmount
        blurMax: chrome ? 40 : 16
        saturation: 1.0
        autoPaddingEnabled: false
        maskEnabled: true
        maskSource: maskSrc
        maskThresholdMin: 0.5
        maskSpreadAtMin: 1.0
    }

    Rectangle {
        anchors.fill: parent
        radius: root.glassRadius
        color: root._tint
        border.width: 1
        border.color: root._rim
        antialiasing: true

        Rectangle {
            visible: !root.chrome
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.leftMargin: Math.max(8, root.glassRadius * 0.45)
            anchors.rightMargin: Math.max(8, root.glassRadius * 0.45)
            anchors.topMargin: 1
            height: 1
            radius: 0.5
            color: root._dark ? "#33FFFFFF" : "#CCFFFFFF"
            opacity: root._dark ? 0.35 : (accent ? 0.7 : 0.9)
        }
    }

    Component.onCompleted: refreshBackdrop()
    onWidthChanged: Qt.callLater(refreshBackdrop)
    onHeightChanged: Qt.callLater(refreshBackdrop)
    onXChanged: Qt.callLater(refreshBackdrop)
    onYChanged: Qt.callLater(refreshBackdrop)
    onBackdropChanged: Qt.callLater(refreshBackdrop)

    Connections {
        target: root.backdrop
        ignoreUnknownSignals: true
        function onContentYChanged() { root.refreshBackdrop() }
        function onContentXChanged() { root.refreshBackdrop() }
        function onWidthChanged() { root.refreshBackdrop() }
        function onHeightChanged() { root.refreshBackdrop() }
    }
}
