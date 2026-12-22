import QtQuick
import QtQuick.Controls
import RaiseHand

// Переход как в Telegram: новый экран справа, предыдущий чуть уезжает влево.
StackView {
    id: stack
    // На ПК страницы не едут вбок: в узком листе это выглядит как уезд влево.
    property bool slide: true
    clip: !slide

    pushEnter: Transition {
        NumberAnimation {
            property: "x"
            from: stack.slide ? stack.width : 0
            to: 0
            duration: stack.slide ? Theme.anim(280) : 0
            easing.type: Easing.OutCubic
        }
        NumberAnimation {
            property: "opacity"
            from: stack.slide ? 1 : 0
            to: 1
            duration: stack.slide ? 0 : Theme.anim(180)
            easing.type: Easing.OutCubic
        }
    }
    pushExit: Transition {
        NumberAnimation {
            property: "x"
            from: 0
            to: stack.slide ? -stack.width * 0.28 : 0
            duration: stack.slide ? Theme.anim(280) : 0
            easing.type: Easing.OutCubic
        }
    }
    popEnter: Transition {
        NumberAnimation {
            property: "opacity"
            from: stack.slide ? 1 : 0
            to: 1
            duration: stack.slide ? 0 : Theme.anim(180)
            easing.type: Easing.OutCubic
        }
        NumberAnimation {
            property: "x"
            to: 0
            duration: stack.slide ? Theme.anim(240) : 0
            easing.type: Easing.OutCubic
        }
    }
    popExit: Transition {
        NumberAnimation {
            property: "opacity"
            to: stack.slide ? 1 : 0
            duration: stack.slide ? 0 : Theme.anim(140)
            easing.type: Easing.InCubic
        }
        NumberAnimation {
            property: "x"
            to: stack.slide ? stack.width : 0
            duration: stack.slide ? Theme.anim(240) : 0
            easing.type: Easing.InCubic
        }
    }
    replaceEnter: Transition {
        NumberAnimation {
            property: "opacity"
            from: 0
            to: 1
            duration: Theme.anim(160)
            easing.type: Easing.OutCubic
        }
    }
}
