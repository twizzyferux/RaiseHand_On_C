import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal nextRequested()
    signal backRequested()

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Text {
            text: "Подтверждение"
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: 28
            font.bold: true
        }
        Text {
            Layout.topMargin: 10
            Layout.fillWidth: true
            text: I18n.t("reg_body")
            color: Theme.muted
            font.family: Theme.fontFamily
            font.pixelSize: 14
            wrapMode: Text.WordWrap
        }

        Item { height: 20 }

        Text {
            text: I18n.t("reg_contact")
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: 16
            font.bold: true
        }
        PillField {
            id: contactField
            Layout.fillWidth: true
            Layout.preferredHeight: 52
            Layout.topMargin: 8
            placeholderText: "ivan@example.com"
            text: App.auth.draftContactValue
        }
        Text {
            text: I18n.t("reg_note")
            color: Theme.hint
            font.family: Theme.fontFamily
            font.pixelSize: 12
            Layout.topMargin: 6
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
        }

        Item { height: 12 }

        GlassButton {
            Layout.alignment: Qt.AlignHCenter
            preferredWidth: Math.min(root.width - 48, 340)
            preferredHeight: 48
            text: contactField.text.indexOf("@") >= 0 ? "Получить код" : "Получить номер"
            onClicked: {
                if (App.auth.sendRegistrationCode(contactField.text) && App.auth.lastDevCode.length > 0)
                    codeField.text = App.auth.lastDevCode
            }
        }

        Timer {
            interval: 3000
            repeat: true
            running: App.auth.callPhone.length > 0 && !App.auth.callConfirmed
            onTriggered: App.auth.pollPhoneCall()
        }

        Text {
            visible: App.auth.callPhone.length > 0
            Layout.fillWidth: true
            Layout.topMargin: 16
            text: "Позвоните на этот номер с телефона, который указали. Звонок сразу сбросится."
            color: Theme.muted
            font.family: Theme.fontFamily
            font.pixelSize: 14
            wrapMode: Text.WordWrap
        }
        Text {
            visible: App.auth.callPhone.length > 0
            text: App.auth.callPhone
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: 28
            font.weight: Font.DemiBold
            Layout.alignment: Qt.AlignHCenter
            Layout.topMargin: 8
        }
        Text {
            visible: App.auth.callPhoneAlt.length > 0 && !App.auth.callConfirmed
            Layout.fillWidth: true
            Layout.topMargin: 8
            text: "Не получается дозвониться? Запасной номер: " + App.auth.callPhoneAlt
            color: Theme.hint
            font.family: Theme.fontFamily
            font.pixelSize: 13
            wrapMode: Text.WordWrap
        }

        Text {
            visible: App.auth.lastDevCode.length > 0
            text: App.auth.lastDevCode
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: 32
            font.weight: Font.DemiBold
            font.letterSpacing: 4
            Layout.alignment: Qt.AlignHCenter
            Layout.topMargin: 14
        }
        Text {
            visible: App.auth.infoMessage.length > 0
            text: App.auth.infoMessage
            color: Theme.primary
            font.family: Theme.fontFamily
            font.pixelSize: 13
            Layout.topMargin: 10
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
        }

        Item { height: 16 }

        Text {
            visible: App.auth.callPhone.length === 0
            text: I18n.t("reg_code")
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: 16
            font.bold: true
        }
        PillField {
            id: codeField
            visible: App.auth.callPhone.length === 0
            Layout.fillWidth: true
            Layout.preferredHeight: visible ? 52 : 0
            Layout.topMargin: visible ? 8 : 0
            placeholderText: "123456"
            inputMethodHints: Qt.ImhDigitsOnly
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

        RulesConsent { Layout.fillWidth: true }
        Item { height: 12 }

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: 56
            SpriteButton {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter
            kind: "next"
            text: "Далее →"
            preferredWidth: Math.min(parent.width, 340)
            onClicked: {
                if (App.auth.completeRegistration(codeField.text))
                    root.nextRequested()
            }
            }
        }
    }
}
