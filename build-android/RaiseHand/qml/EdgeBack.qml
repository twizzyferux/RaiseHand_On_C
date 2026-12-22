import QtQuick
import QtQuick.Controls
import RaiseHand

// Жест «назад»: пока палец на экране, страница едет 1:1; после отпускания
// либо доезжает, либо возвращается. Без пружины во время перетаскивания.
MouseArea {
    id: edge
    property StackView stack: null

    z: 40
    anchors.left: parent.left
    anchors.top: parent.top
    anchors.bottom: parent.bottom
    width: Qt.platform.os === "android" ? 20 : 16
    enabled: !PcBuild && stack && stack.depth > 1 && App.call.state === "idle"
    preventStealing: true

    property real originX: 0
    property real originY: 0
    property real pressMs: 0
    property bool tracking: false
    // страница под текущей: StackView после перехода ставит ей visible: false,
    // и сдвиг чата открывает пустой фон, а не чаты или группы
    property Item revealed: null
    property int snapsLeft: 0

    function topItem() { return stack ? stack.currentItem : null }
    function underItem() { return (stack && stack.depth > 1) ? stack.get(stack.depth - 2) : null }

    function showUnder(item, x) {
        if (!item)
            return
        item.visible = true
        item.opacity = 1
        item.z = 0
        if (stack.contentItem)
            stack.contentItem.clip = false
        item.width = stack.width
        item.height = stack.height
        item.x = x
        revealed = item
    }

    function hideRevealed() {
        if (revealed) {
            revealed.visible = false
            revealed.x = 0
        }
        revealed = null
    }

    function follow(dx) {
        if (!stack)
            return
        const w = Math.max(1, stack.width)
        const travel = Math.max(0, Math.min(dx, w))
        const top = topItem()
        const under = underItem()
        if (top) {
            top.z = 1
            top.x = travel
        }
        if (under)
            showUnder(under, -w * 0.28 * (1 - travel / w))
    }

    function commitExit() {
        const top = topItem()
        const under = underItem()
        if (!top)
            return
        exitTop.target = top
        exitTop.from = top.x
        exitTop.to = stack.width
        exitTop.restart()
        if (under) {
            exitUnder.target = under
            exitUnder.from = under.x
            exitUnder.to = 0
            exitUnder.restart()
        }
    }

    function releaseDrag(dx) {
        const top = topItem()
        const under = underItem()
        const dt = Math.max(1, Date.now() - pressMs)
        const fling = dx / dt > 0.45
        if (dx > 28 || fling) {
            commitExit()
            return
        }
        snapsLeft = 0
        if (top) {
            snapsLeft++
            snapTop.target = top
            snapTop.from = top.x
            snapTop.to = 0
            snapTop.restart()
        }
        if (under) {
            snapsLeft++
            snapUnder.target = under
            snapUnder.from = under.x
            snapUnder.to = 0
            snapUnder.restart()
        }
    }

    function snapSettled() {
        snapsLeft = Math.max(0, snapsLeft - 1)
        if (snapsLeft === 0)
            hideRevealed()
    }

    onPressed: (mouse) => {
        originX = mouse.x
        originY = mouse.y
        pressMs = Date.now()
        tracking = false
    }
    onPositionChanged: (mouse) => {
        const dx = mouse.x - originX
        const dy = Math.abs(mouse.y - originY)
        if (!tracking && dx > 8 && dy < 36)
            tracking = true
        if (tracking)
            follow(dx)
    }
    onReleased: (mouse) => {
        if (!tracking)
            return
        const dx = mouse.x - originX
        tracking = false
        releaseDrag(dx)
    }
    onCanceled: {
        if (!tracking)
            return
        tracking = false
        releaseDrag(0)
    }

    NumberAnimation {
        id: exitTop
        property: "x"
        duration: Theme.anim(220)
        easing.type: Easing.OutCubic
        onFinished: {
            const top = edge.topItem()
            const under = edge.underItem()
            if (under)
                under.x = 0
            if (top && top.leaving !== undefined)
                top.leaving = true
            App.chat.refreshChats()
            App.chat.refreshGroups()
            edge.revealed = null
            if (edge.stack)
                edge.stack.pop(StackView.Immediate)
        }
    }
    NumberAnimation {
        id: exitUnder
        property: "x"
        duration: Theme.anim(220)
        easing.type: Easing.OutCubic
    }
    NumberAnimation {
        id: snapTop
        property: "x"
        duration: Theme.anim(180)
        easing.type: Easing.OutCubic
        onStopped: edge.snapSettled()
    }
    NumberAnimation {
        id: snapUnder
        property: "x"
        duration: Theme.anim(180)
        easing.type: Easing.OutCubic
        onStopped: edge.snapSettled()
    }
}
