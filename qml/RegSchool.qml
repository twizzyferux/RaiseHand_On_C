import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal nextRequested()
    signal backRequested()
    property var cityNames: []
    property bool hold: false

    function refreshCities() {
        App.auth.draftCity = cityField.text
        if (hold)
            return
        if (!cityField.activeFocus) {
            cityNames = []
            return
        }
        const typed = cityField.text.trim().toLowerCase()
        const list = App.auth.citySuggestions(cityField.text, 80)
        if (list.length === 1 && String(list[0]).toLowerCase() === typed)
            cityNames = []
        else
            cityNames = list
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Text {
            text: "Где вы учитесь?"
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: PcBuild ? 32 : 28
            font.bold: true
        }
        Text {
            Layout.topMargin: 10
            Layout.fillWidth: true
            text: "Введите город и код группы,\nкоторый создал учитель."
            color: Theme.muted
            font.family: Theme.fontFamily
            font.pixelSize: 14
            wrapMode: Text.WordWrap
        }

        GridLayout {
            columns: PcBuild ? 2 : 1
            columnSpacing: 16
            rowSpacing: PcBuild ? 0 : 16
            Layout.fillWidth: true
            Layout.topMargin: 22

            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                Layout.preferredWidth: 1
                Layout.minimumWidth: 0
                spacing: 0
                Text {
                    text: "Город"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
                PillField {
                    id: cityField
                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                    Layout.topMargin: 8
                    placeholderText: "Москва"
                    text: App.auth.draftCity
                    onTextChanged: root.refreshCities()
                    onActiveFocusChanged: root.refreshCities()
                }
                Text {
                    text: "Мин. 2 символа. Список можно прокручивать."
                    color: Theme.hint
                    font.family: Theme.fontFamily
                    font.pixelSize: 12
                    Layout.topMargin: 6
                }
                SuggestList {
                    Layout.fillWidth: true
                    Layout.topMargin: 8
                    Layout.preferredHeight: implicitHeight
                    names: root.cityNames
                    onPicked: function (name) {
                        root.hold = true
                        cityField.text = name
                        root.cityNames = []
                        cityField.focus = false
                        root.hold = false
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                Layout.preferredWidth: 1
                Layout.minimumWidth: 0
                spacing: 0
                Text {
                    text: "Код приглашения"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
                PillField {
                    id: inviteField
                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                    Layout.topMargin: 8
                    placeholderText: "Код группы"
                    text: App.auth.draftInvite
                    inputMethodHints: Qt.ImhUppercaseOnly
                    onEditingFinished: {
                        const formatted = App.auth.formatInvite(text)
                        if (formatted !== text)
                            text = formatted
                        App.auth.draftInvite = formatted
                    }
                    onTextChanged: App.auth.draftInvite = text
                }
                Text {
                    text: "Код можно узнать у учителя или в чате класса"
                    color: Theme.hint
                    font.family: Theme.fontFamily
                    font.pixelSize: 12
                    Layout.topMargin: 6
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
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
                if (App.auth.applySchool(cityField.text, inviteField.text))
                    root.nextRequested()
            }
            }
        }
    }
}
