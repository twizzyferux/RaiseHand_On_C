import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal nextRequested()
    signal backRequested()
    property var cityNames: []
    property var schoolNames: []
    property bool hold: false

    function matchesOne(list, typed) {
        return list.length === 1 && String(list[0]).toLowerCase() === typed
    }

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
        cityNames = matchesOne(list, typed) ? [] : list
    }

    function refreshSchools() {
        if (hold)
            return
        if (!schoolField.activeFocus || cityField.text.trim().length < 2) {
            schoolNames = []
            return
        }
        const typed = schoolField.text.trim().toLowerCase()
        const list = App.auth.schoolSuggestions(cityField.text, schoolField.text, 800)
        schoolNames = matchesOne(list, typed) ? [] : list
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Text {
            text: "Где вы работаете?"
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: PcBuild ? 32 : 28
            font.bold: true
        }

        GridLayout {
            columns: PcBuild ? 2 : 1
            columnSpacing: 16
            rowSpacing: PcBuild ? 0 : 14
            Layout.fillWidth: true
            Layout.topMargin: 24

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
                    onTextChanged: {
                        App.auth.draftCity = text
                        root.refreshCities()
                    }
                    onActiveFocusChanged: root.refreshCities()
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
                        schoolField.forceActiveFocus()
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
                    text: "Школа"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
                PillField {
                    id: schoolField
                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                    Layout.topMargin: 8
                    placeholderText: "Школа №67. Если её нет в списке, введите название"
                    text: App.auth.draftSchoolName
                    onTextChanged: {
                        App.auth.draftSchoolName = text
                        root.refreshSchools()
                    }
                    onActiveFocusChanged: root.refreshSchools()
                }
                SuggestList {
                    Layout.fillWidth: true
                    Layout.topMargin: 8
                    Layout.preferredHeight: implicitHeight
                    names: root.schoolNames
                    onPicked: function (name) {
                        root.hold = true
                        schoolField.text = name
                        root.schoolNames = []
                        schoolField.focus = false
                        root.hold = false
                    }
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
                if (App.auth.applyWork(cityField.text, schoolField.text))
                    root.nextRequested()
            }
            }
        }
    }

}
