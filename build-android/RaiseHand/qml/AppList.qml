import QtQuick
import RaiseHand

// Новые строки появляются снизу и слегка проявляются. История при открытии
// списка не анимируется — только вставка и удаление.
ListView {
    add: Transition {
        NumberAnimation {
            property: "opacity"
            from: 0
            to: 1
            duration: Theme.anim(160)
            easing.type: Easing.OutCubic
        }
        NumberAnimation {
            property: "y"
            from: 12
            to: 0
            duration: Theme.anim(180)
            easing.type: Easing.OutCubic
        }
    }
    addDisplaced: Transition {
        NumberAnimation {
            properties: "y"
            duration: Theme.anim(180)
            easing.type: Easing.OutCubic
        }
    }
    remove: Transition {
        NumberAnimation {
            property: "opacity"
            to: 0
            duration: Theme.anim(120)
            easing.type: Easing.InCubic
        }
    }
    removeDisplaced: Transition {
        NumberAnimation {
            properties: "y"
            duration: Theme.anim(180)
            easing.type: Easing.OutCubic
        }
    }
}
