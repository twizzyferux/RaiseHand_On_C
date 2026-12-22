import QtQuick
import QtQuick.Controls
import RaiseHand

Popup {
    enter: Transition {
        NumberAnimation {
            property: "opacity"
            from: 0
            to: 1
            duration: Theme.anim(180)
            easing.type: Easing.OutCubic
        }
        NumberAnimation {
            property: "scale"
            from: 0.96
            to: 1
            duration: Theme.anim(200)
            easing.type: Easing.OutCubic
        }
    }
    exit: Transition {
        NumberAnimation {
            property: "opacity"
            to: 0
            duration: Theme.anim(120)
            easing.type: Easing.InCubic
        }
        NumberAnimation {
            property: "scale"
            to: 0.98
            duration: Theme.anim(120)
            easing.type: Easing.InCubic
        }
    }
}
