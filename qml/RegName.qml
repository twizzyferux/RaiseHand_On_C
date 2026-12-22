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
            text: "Как вас зовут?"
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: PcBuild ? 32 : 28
            font.bold: true
        }

        GridLayout {
            columns: PcBuild ? 2 : 1
            columnSpacing: 16
            rowSpacing: PcBuild ? 0 : 20
            Layout.fillWidth: true
            Layout.topMargin: PcBuild ? 20 : 28

            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                Layout.preferredWidth: 1
                Layout.minimumWidth: 0
                spacing: 0
                Text {
                    text: "Имя"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
                PillField {
                    id: firstField
                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                    Layout.topMargin: 8
                    placeholderText: "например, Иван"
                    text: App.auth.draftFirstName
                    onTextChanged: App.auth.draftFirstName = text
                }
                Text {
                    text: "Имя видят все в приложении"
                    color: Theme.hint
                    font.family: Theme.fontFamily
                    font.pixelSize: 12
                    Layout.topMargin: 6
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                Layout.preferredWidth: 1
                Layout.minimumWidth: 0
                spacing: 0
                Text {
                    text: "Фамилия"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
                PillField {
                    id: lastField
                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                    Layout.topMargin: 8
                    placeholderText: "например, Иванов"
                    text: App.auth.draftLastName
                    onTextChanged: App.auth.draftLastName = text
                }
                Text {
                    text: "Фамилию видят все в приложении"
                    color: Theme.hint
                    font.family: Theme.fontFamily
                    font.pixelSize: 12
                    Layout.topMargin: 6
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                }
            }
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
                App.auth.draftFirstName = firstField.text
                App.auth.draftLastName = lastField.text
                if (firstField.text.trim().length < 2 || lastField.text.trim().length < 2)
                    return
                root.nextRequested()
            }
            }
        }
    }
}
