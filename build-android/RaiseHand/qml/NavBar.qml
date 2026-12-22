import QtQuick
import RaiseHand

Item {
    id: root
    property string current: "chats"
    property Item backdrop: null
    signal tabClicked(string key)

    height: 72
    width: parent ? Math.min(parent.width - 24, 360) : 360

    function selectTab(key) {
        if (!key || key === current)
            return
        current = key
        tabClicked(key)
    }

    function syncHome(snap) {
        for (var i = 0; i < tabRow.count; i++) {
            var item = tabRow.itemAt(i)
            if (!item || item.key !== current)
                continue
            indicator.anchorHome = tabs.x + item.x + item.width / 2
            if (snap && !indicator.held && !indicator.moving)
                indicator.anchor = indicator.anchorHome
            return
        }
    }

    function nearestCenter(cx) {
        var bestKey = current
        var bestDist = 1e9
        for (var i = 0; i < tabRow.count; i++) {
            var item = tabRow.itemAt(i)
            if (!item)
                continue
            var mid = tabs.x + item.x + item.width / 2
            var dist = Math.abs(mid - cx)
            if (dist < bestDist) {
                bestDist = dist
                bestKey = item.key
            }
        }
        return bestKey
    }

    LiquidGlass {
        anchors.fill: parent
        glassRadius: height / 2
        elevated: false
        chrome: true
        blurAmount: 0.92
        backdrop: root.backdrop
    }

    Item {
        id: stage
        anchors.fill: parent
        z: 2
        clip: true

        Item {
            id: indicator
            property real anchorHome: 0
            property real anchor: 0
            property bool held: false
            property bool moving: anchorAnim.running
            readonly property real pad: 6
            readonly property real restW: 86
            readonly property real restH: 58
            readonly property real full: stage.height - pad * 2
            property real morph: held ? 1 : 0
            width: restW + (full - restW) * morph
            height: restH + (full - restH) * morph
            x: Math.max(pad, Math.min(stage.width - width - pad, anchor - width / 2))
            y: (stage.height - height) / 2
            z: 3

            function glide() {
                anchorAnim.stop()
                anchorAnim.from = anchor
                anchorAnim.to = anchorHome
                anchorAnim.start()
            }

            Behavior on morph {
                NumberAnimation { duration: Theme.anim(220); easing.type: Easing.OutCubic }
            }
            NumberAnimation {
                id: anchorAnim
                target: indicator
                property: "anchor"
                duration: Theme.anim(220)
                easing.type: Easing.OutCubic
            }

            Rectangle {
                anchors.fill: parent
                radius: height / 2
                color: Theme.dark ? Qt.rgba(Theme.primary.r, Theme.primary.g, Theme.primary.b, 0.92)
                                  : Theme.card
                antialiasing: true
            }
        }

        Row {
            id: tabs
            anchors.centerIn: parent
            spacing: 2
            z: 4
            onXChanged: root.syncHome(true)
            onWidthChanged: root.syncHome(true)

            Repeater {
                id: tabRow
                model: [
                    { key: "search" },
                    { key: "chats" },
                    { key: "groups" },
                    { key: "settings" }
                ]
                delegate: Item {
                    required property var modelData
                    readonly property string key: modelData.key
                    width: 84
                    height: 56
                    property bool active: key === root.current

                    Column {
                        anchors.centerIn: parent
                        spacing: 2

                        Item {
                            anchors.horizontalCenter: parent.horizontalCenter
                            width: 24
                            height: 24
                            scale: active ? 1 : 0.9
                            Behavior on scale {
                                NumberAnimation { duration: Theme.anim(180); easing.type: Easing.OutCubic }
                            }

                            AccentGlyph {
                                anchors.fill: parent
                                name: modelData.key
                                mask: active ? "active" : "idle"
                                tint: active ? (Theme.dark ? Theme.primaryText : Theme.primary) : Theme.navIdle
                            }
                        }

                        Text {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: I18n.t(modelData.key)
                            color: active ? (Theme.dark ? Theme.primaryText : Theme.primary) : Theme.navIdle
                            font.family: Theme.fontFamily
                            font.pixelSize: 10
                            font.bold: active
                            font.italic: false
                        }
                    }
                }
            }
        }

        MouseArea {
            anchors.fill: parent
            z: 3
            preventStealing: true
            property bool armed: false
            property real pressX: 0
            property real pressY: 0

            function tabAt(px) {
                for (var i = 0; i < tabRow.count; i++) {
                    var item = tabRow.itemAt(i)
                    if (!item)
                        continue
                    var left = tabs.x + item.x
                    if (px >= left && px <= left + item.width)
                        return item.key
                }
                return ""
            }

            onPressed: (mouse) => {
                pressX = mouse.x
                pressY = mouse.y
                armed = mouse.x >= indicator.x && mouse.x <= indicator.x + indicator.width
                        && mouse.y >= indicator.y && mouse.y <= indicator.y + indicator.height
                if (armed) {
                    anchorAnim.stop()
                    indicator.held = true
                }
            }
            onPositionChanged: (mouse) => {
                if (!armed || !indicator.held)
                    return
                var half = indicator.width / 2
                indicator.anchor = Math.max(indicator.pad + half,
                                            Math.min(stage.width - indicator.pad - half, mouse.x))
            }
            onReleased: (mouse) => {
                if (armed) {
                    var key = root.nearestCenter(indicator.anchor)
                    indicator.held = false
                    if (key.length && key !== root.current)
                        root.selectTab(key)
                    else
                        indicator.glide()
                } else {
                    var tapped = tabAt(mouse.x)
                    if (tapped.length)
                        root.selectTab(tapped)
                }
                armed = false
            }
            onCanceled: {
                indicator.held = false
                armed = false
                indicator.glide()
            }
        }
    }

    onCurrentChanged: {
        syncHome(false)
        if (!indicator.held)
            indicator.glide()
    }
    onWidthChanged: syncHome(true)
    Component.onCompleted: Qt.callLater(function() { syncHome(true) })
}
