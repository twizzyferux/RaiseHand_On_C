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
            text: "Введите пароль"
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: PcBuild ? 32 : 28
            font.bold: true
        }

        GridLayout {
            columns: PcBuild ? 2 : 1
            columnSpacing: 16
            rowSpacing: PcBuild ? 0 : 16
            Layout.fillWidth: true
            Layout.topMargin: PcBuild ? 20 : 28

            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                Layout.preferredWidth: 1
                Layout.minimumWidth: 0
                spacing: 0
                Text {
                    text: "Пароль"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
                PasswordField {
                    id: pass1
                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                    Layout.topMargin: 8
                    placeholderText: "Пароль"
                }
                PasswordMeter {
                    password: pass1.text
                    Layout.fillWidth: true
                    Layout.topMargin: 16
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                Layout.preferredWidth: 1
                Layout.minimumWidth: 0
                spacing: 0
                Text {
                    text: "Подтверждение пароля"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
                PasswordField {
                    id: pass2
                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                    Layout.topMargin: 8
                    placeholderText: "Подтверждение пароля"
                }
            }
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
            preferredWidth: PcBuild ? parent.width : Math.min(parent.width, 340)
            onClicked: {
                if (App.auth.savePasswordDraft(pass1.text, pass2.text))
                    root.nextRequested()
            }
            }
        }
    }
}
