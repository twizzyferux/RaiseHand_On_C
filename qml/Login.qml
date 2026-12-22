import QtQuick
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal loggedIn()
    signal backRequested()


    function dismiss() { backRequested(); return true }

    Rectangle { anchors.fill: parent; color: Theme.bg }

    Item {
        anchors.fill: parent

        Rectangle {
            visible: PcBuild
            anchors.horizontalCenter: panel.horizontalCenter
            y: panel.y + 10
            width: panel.width
            height: panel.height
            radius: 28
            color: "#142E2A36"
        }

        Rectangle {
            id: panel
            anchors.centerIn: parent
            width: PcBuild ? Math.min(440, parent.width - 80) : parent.width
            height: PcBuild ? Math.min(560, parent.height - 64) : parent.height
            radius: PcBuild ? 28 : 0
            color: PcBuild ? "#FFFFFF" : "transparent"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: PcBuild ? 36 : Theme.pagePadding
        spacing: 0

        RegChrome {
            Layout.fillWidth: true
            caption: "Вход"
            onBackRequested: root.backRequested()
        }

        Item { height: 12 }

        Text {
            text: "Войдите в аккаунт"
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: 28
            font.bold: true
        }

        Item { height: 28 }

        Text {
            text: "Логин / ID"
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: 16
            font.bold: true
        }
        PillField {
            id: loginField
            Layout.fillWidth: true
            Layout.preferredHeight: 52
            Layout.topMargin: 8
            placeholderText: "ID или ник"
            text: ""
        }
        Text {
            text: "Тот же ID, что в профиле"
            color: Theme.hint
            font.family: Theme.fontFamily
            font.pixelSize: 12
            Layout.topMargin: 6
        }

        Item { height: 16 }

        Text {
            text: "Пароль"
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: 16
            font.bold: true
        }
        PasswordField {
            id: passwordField
            Layout.fillWidth: true
            Layout.preferredHeight: 52
            Layout.topMargin: 8
            placeholderText: "Пароль"
            text: ""
            Keys.onReturnPressed: root.doLogin()
        }

        Text {
            visible: App.auth.lastError.length > 0
            text: App.auth.lastError
            color: Theme.danger
            font.family: Theme.fontFamily
            font.pixelSize: 13
            Layout.topMargin: 10
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
        }

        Item { Layout.fillHeight: true }

        Item { height: 12 }

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: 56
            SpriteButton {
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.verticalCenter: parent.verticalCenter
                kind: "next"
                text: "Войти"
                preferredWidth: PcBuild ? parent.width : Math.min(parent.width, 340)
                onClicked: root.doLogin()
            }
        }
    }
        }
    }

    function doLogin() {
        App.prefs.rememberLogin = true
        if (App.auth.login(loginField.text, passwordField.text, true))
            root.loggedIn()
    }
}
