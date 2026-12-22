import QtQuick
import RaiseHand

Item {
    id: root
    property string password: ""

    readonly property string compact: password.replace(/\s/g, "")
    readonly property bool lower: /[a-zа-яё]/.test(compact)
    readonly property bool upper: /[A-ZА-ЯЁ]/.test(compact)
    readonly property bool special: /[^0-9A-Za-zА-Яа-яЁё]/.test(compact)
    readonly property bool longEnough: compact.length >= 6
    readonly property bool ready: lower && upper && special && longEnough

    implicitWidth: Math.max(rules.implicitWidth, done.implicitWidth)
    implicitHeight: ready ? done.implicitHeight : rules.implicitHeight

    Column {
        id: rules
        width: parent.width
        spacing: 14
        opacity: root.ready ? 0 : 1
        visible: opacity > 0.01
        Behavior on opacity { NumberAnimation { duration: Theme.anim(220); easing.type: Easing.OutCubic } }

        Row {
            width: parent.width
            spacing: 8
            PasswordRule { mark: "a-z"; caption: "Строчные"; on: root.lower }
            PasswordRule { mark: "A-Z"; caption: "Прописные"; on: root.upper }
            PasswordRule { mark: "@#"; caption: "Символ"; on: root.special }
            PasswordRule { mark: "6+"; caption: "Длина"; on: root.longEnough }
        }

        Text {
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            text: "Не применяйте пароли, используемые для других сайтов, и пароли, которые можно легко подобрать."
            color: Theme.muted
            font.family: Theme.fontFamily
            font.pixelSize: Theme.sp(14)
            font.italic: false
        }
    }

    Row {
        id: done
        width: parent.width
        spacing: 10
        opacity: root.ready ? 1 : 0
        visible: opacity > 0.01
        Behavior on opacity { NumberAnimation { duration: Theme.anim(220); easing.type: Easing.OutCubic } }

        Rectangle {
            width: 28
            height: 28
            radius: 14
            color: Theme.primary
            scale: root.ready ? 1 : 0.7
            Behavior on scale { NumberAnimation { duration: Theme.anim(240); easing.type: Easing.OutBack } }
            AccentGlyph {
                anchors.centerIn: parent
                width: 16
                height: 16
                name: "check"
                tint: "white"
            }
        }
        Text {
            width: parent.width - 38
            anchors.verticalCenter: parent.verticalCenter
            wrapMode: Text.WordWrap
            text: "Пароль подходит. Осталось только подтвердить его."
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: Theme.sp(15)
            font.italic: false
        }
    }
}
