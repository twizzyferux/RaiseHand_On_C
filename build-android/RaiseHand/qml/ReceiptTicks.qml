import QtQuick
import RaiseHand

// Две белые галочки на исходящих, фиолетовые в списке чатов.
// Без сети у сообщения, отправленного офлайн, вместо галочки — часы.
Canvas {
    id: root
    property bool read: false
    property bool onOutgoing: false
    property bool waiting: false

    property real glyphScale: 0.75

    width: (waiting ? 14 : (read ? 20 : 12)) * glyphScale
    height: 14 * glyphScale
    antialiasing: true

    onReadChanged: requestPaint()
    onOnOutgoingChanged: requestPaint()
    onWaitingChanged: requestPaint()
    onWidthChanged: requestPaint()
    Component.onCompleted: requestPaint()

    onPaint: {
        const ctx = getContext("2d")
        ctx.reset()
        if (root.waiting)
            return
        const dpr = Screen.devicePixelRatio || 1
        ctx.scale(dpr * root.glyphScale, dpr * root.glyphScale)
        ctx.strokeStyle = root.onOutgoing ? "#FFFFFF" : (root.read ? Theme.primary : "#D7D0E6")
        ctx.lineWidth = 1.8
        ctx.lineCap = "round"
        ctx.lineJoin = "round"
        function mark(x) {
            ctx.beginPath()
            ctx.moveTo(x, 7.2)
            ctx.lineTo(x + 3.1, 10.6)
            ctx.lineTo(x + 8.2, 3.4)
            ctx.stroke()
        }
        mark(1.2)
        if (root.read)
            mark(8.2)
    }

    canvasSize: Qt.size(width * (Screen.devicePixelRatio || 1),
                         height * (Screen.devicePixelRatio || 1))

    AccentGlyph {
        anchors.fill: parent
        visible: root.waiting
        name: "clock"
        tint: root.onOutgoing ? "#FFFFFF" : Theme.muted
    }
}
