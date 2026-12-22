import QtQuick
import RaiseHand

Item {
    id: root
    width: Theme.phoneWidth
    height: 210

    readonly property real sx: width / 380
    readonly property real bw: 127 * sx
    readonly property real bh: 39 * sx

    property real wave: 0
    NumberAnimation on wave {
        from: 0
        to: Math.PI * 2
        duration: 18000
        loops: Animation.Infinite
        running: true
    }

    component BubbleGroup: Item {
        id: g
        property real bx
        property real by
        property color col
        property var dots
        property real phase
        property real period

        width: root.width
        height: root.height
        y: Math.sin(root.wave * (5.6 / period) + phase) * 5

        function lx(x) { return (x - 29) * root.sx }
        function ty(yBottom, h) { return (211 - (yBottom + h + 8)) * root.sx }

        Rectangle {
            x: g.lx(g.bx)
            y: g.ty(g.by, 39)
            width: root.bw
            height: root.bh
            radius: height / 2
            color: g.col
        }

        Repeater {
            model: g.dots
            delegate: Rectangle {
                required property var modelData
                x: g.lx(modelData[0])
                y: g.ty(modelData[1], modelData[2])
                width: modelData[2] * root.sx
                height: width
                radius: width / 2
                color: g.col
            }
        }
    }

    BubbleGroup {
        bx: 56; by: 172; col: Theme.bubbleColors[0]; phase: 0; period: 5.5
        dots: [[44,147,25],[34,127,20],[29,110,15]]
    }
    BubbleGroup {
        bx: 276; by: 152; col: Theme.bubbleColors[1]; phase: 1.7; period: 7.2
        dots: [[393,129,20],[406,113,15]]
    }
    BubbleGroup {
        bx: 141; by: 125; col: Theme.bubbleColors[2]; phase: 3.1; period: 4.4
        dots: [[134,110,15]]
    }
    BubbleGroup {
        bx: 230; by: 79; col: Theme.bubbleColors[3]; phase: 4.4; period: 8.1
        dots: [[218,54,25],[208,34,20],[203,17,15]]
    }
    BubbleGroup {
        bx: 44; by: 64; col: Theme.bubbleColors[4]; phase: 0.9; period: 6.0
        dots: [[159,37,25],[174,17,20]]
    }
    BubbleGroup {
        bx: 247; by: 34; col: Theme.bubbleColors[5]; phase: 2.4; period: 9.0
        dots: [[367,17,15]]
    }
}
