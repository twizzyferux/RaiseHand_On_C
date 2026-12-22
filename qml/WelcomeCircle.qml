import QtQuick
import RaiseHand

Item {
    id: root

    ListModel { id: bubbles }

    function angDist(a, b) {
        let d = Math.abs(a - b) % 360
        return d > 180 ? 360 - d : d
    }

    function rebuild() {
        if (width < 80 || height < 80 || bubbles.count > 0)
            return
        const colors = ["#a78bfa", "#80bfff", "#ff8a80", "#8ce0b0", "#ffb07c", "#ff8fab"]
        const scale = Math.min(1, Math.min(width, height) / 760)
        const rings = [
            { count: 12, r: 286 * scale, len0: 74, len1: 92, h0: 26, h1: 32 },
            { count: 8, r: 176 * scale, len0: 58, len1: 72, h0: 22, h1: 26 },
            { count: 6, r: 72 * scale, len0: 52, len1: 64, h0: 20, h1: 24 }
        ]
        const placed = []
        const spin = Math.random() * 360
        for (let ri = 0; ri < rings.length; ++ri) {
            const ring = rings[ri]
            const offset = spin + Math.random() * (360 / ring.count)
            for (let i = 0; i < ring.count; ++i) {
                const angle = (offset + (360 / ring.count) * i) % 360
                const banned = {}
                for (let p = 0; p < placed.length; ++p) {
                    if (angDist(placed[p].a, angle) < 32)
                        banned[placed[p].c] = true
                }
                let pool = colors.filter(c => !banned[c])
                if (!pool.length)
                    pool = colors
                const color = pool[Math.floor(Math.random() * pool.length)]
                bubbles.append({
                    angle: angle * Math.PI / 180,
                    radius: ring.r,
                    col: color,
                    len: Math.round(ring.len0 + Math.random() * (ring.len1 - ring.len0)),
                    pill: Math.round(ring.h0 + Math.random() * (ring.h1 - ring.h0)),
                    tailLeft: Math.random() < 0.5,
                    dots: 1 + Math.floor(Math.random() * 3),
                    ring: 4 + ri
                })
                placed.push({ a: angle, c: color })
            }
        }
    }

    onWidthChanged: rebuild()
    onHeightChanged: rebuild()

    Repeater {
        model: bubbles
        delegate: Item {
            required property real angle
            required property real radius
            required property string col
            required property real len
            required property real pill
            required property bool tailLeft
            required property int dots
            required property int ring

            z: ring
            width: len
            height: pill
            x: root.width / 2 + Math.sin(angle) * radius - len / 2
            y: root.height / 2 - Math.cos(angle) * radius - pill / 2

            Rectangle {
                anchors.fill: parent
                radius: height / 2
                color: col
            }

            Repeater {
                model: dots
                delegate: Rectangle {
                    required property int index
                    property real dotScale: dots === 1 ? 0.385
                                           : index === 0 ? 0.641
                                           : index === 1 ? 0.513 : 0.385
                    property real drop: dots === 1 ? 0.051
                                       : dots === 2 ? (index === 0 ? 0.051 : 0.692)
                                       : (index === 0 ? 0 : index === 1 ? 0.641 : 1.205)
                    property real hang: dots === 1 ? -0.205
                                       : dots === 2 ? (index === 0 ? -0.308 : -0.590)
                                       : (index === 0 ? -0.308 : index === 1 ? -0.564 : -0.692)
                    width: pill * dotScale
                    height: width
                    radius: width / 2
                    color: col
                    y: pill + pill * drop
                    x: tailLeft ? pill * hang : len - width - pill * hang
                }
            }
        }
    }
}
