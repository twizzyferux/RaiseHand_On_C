import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal newChatRequested()
    signal openChat(int peerId, string title)

    property var results: []
    property var history: []
    property bool showingHistory: true
    property string filterText: ""
    onFilterTextChanged: runSearch(filterText)

    function reloadHistory() {
        history = App.auth.searchHistory(24)
    }
    Component.onCompleted: reloadHistory()

    function runSearch(text) {
        const q = (text || "").trim()
        if (!q.length) {
            showingHistory = true
            results = []
            reloadHistory()
            return
        }
        showingHistory = false
        const found = App.auth.searchUsers(q, 40)
        const next = []
        const n = found ? found.length : 0
        for (let i = 0; i < n; ++i)
            next.push(found[i])
        results = next
    }

    function openUser(row) {
        if (!row || !row.userId)
            return
        App.auth.rememberSearchUser(row.userId)
        App.auth.addContactByPublicId(row.publicId)
        App.chat.refreshChats()
        App.chat.openChat(row.userId, row.displayName || row.publicId)
        root.openChat(row.userId, row.displayName || row.publicId)
        reloadHistory()
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.leftMargin: PcBuild ? 8 : 16
        anchors.rightMargin: PcBuild ? 8 : 16
        spacing: 0

        Item {
            Layout.fillWidth: true
            visible: !PcBuild
            Layout.preferredHeight: PcBuild ? 0 : 108
            Text {
                id: searchTitle
                anchors.left: parent.left
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 10
                anchors.right: searchWait.left
                anchors.rightMargin: 8
                text: I18n.t("search")
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: PcBuild ? 22 : 34
                font.bold: true
                font.italic: false
                elide: Text.ElideRight
            }
            NetWait {
                id: searchWait
                anchors.right: searchPlus.left
                anchors.rightMargin: 8
                anchors.verticalCenter: searchTitle.verticalCenter
            }
            KitIconButton {
                id: searchPlus
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 8
                width: 48; height: 48
                iconName: "plus"
                filled: true
                iconSize: 20
                onClicked: root.newChatRequested()
            }
        }

        Rectangle {
            visible: !PcBuild
            Layout.fillWidth: true
            Layout.preferredHeight: PcBuild ? 0 : 48
            radius: 16
            color: Theme.fieldBg
            Item {
                anchors.fill: parent
                anchors.leftMargin: 14
                anchors.rightMargin: 14
                SmoothImage {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 20
                    height: 20
                    source: Theme.kit("search", "idle")
                }
                TextField {
                    id: query
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.leftMargin: 28
                    anchors.verticalCenter: parent.verticalCenter
                    height: 36
                    placeholderText: "ID, ник или имя"
                    color: Theme.ink
                    placeholderTextColor: Theme.hint
                    font.family: Theme.fontFamily
                    font.pixelSize: 15
                    font.italic: false
                    verticalAlignment: TextInput.AlignVCenter
                    background: Item {}
                    selectByMouse: true
                    onTextChanged: root.runSearch(text)
                    onAccepted: root.runSearch(text)
                }
            }
        }
        Item { height: PcBuild ? 8 : 14 }

        RowLayout {
            Layout.fillWidth: true
            visible: root.showingHistory
            Text {
                Layout.fillWidth: true
                text: "История поиска"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 15
                font.bold: true
                font.italic: false
            }
            Text {
                visible: root.history.length > 0
                text: "Очистить"
                color: Theme.primary
                font.family: Theme.fontFamily
                font.pixelSize: 13
                font.italic: false
                HitArea {
                    anchors.fill: parent
                    anchors.margins: -6
                    onClicked: {
                        App.auth.clearSearchHistory()
                        root.reloadHistory()
                    }
                }
            }
        }

        Text {
            visible: !root.showingHistory
            text: "Результаты"
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: 15
            font.bold: true
            font.italic: false
        }

        AppList {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            bottomMargin: PcBuild ? 12 : 150
            add: Transition {
                NumberAnimation { property: "opacity"; from: 0; to: 1; duration: Theme.anim(120) }
            }
            addDisplaced: Transition {}
            model: root.showingHistory ? root.history : root.results
            spacing: 2
            delegate: Item {
                width: ListView.view.width
                height: PcBuild ? 66 : 64
                required property var modelData
                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: PcBuild ? 6 : 0
                    anchors.rightMargin: PcBuild ? 6 : 0
                    spacing: 12
                    AvatarCircle {
                        seed: modelData.userId
                        label: modelData.displayName
                        imageSource: modelData.avatarUrl || ""
                        size: PcBuild ? 46 : 48
                    }
                    Column {
                        Layout.fillWidth: true
                        spacing: 2
                        Text {
                            width: parent.width
                            text: modelData.displayName
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 16
                            font.weight: Font.DemiBold
                            font.italic: false
                            elide: Text.ElideRight
                        }
                        Text {
                            width: parent.width
                            text: "ID " + modelData.publicId + (modelData.role === "admin" ? " · админ" : (modelData.role === "teacher" ? " · учитель" : ""))
                            color: Theme.muted
                            font.family: Theme.fontFamily
                            font.pixelSize: 13
                            font.italic: false
                            elide: Text.ElideRight
                        }
                    }
                    AccentGlyph {
                        Layout.preferredWidth: 18
                        Layout.preferredHeight: 18
                        Layout.alignment: Qt.AlignVCenter
                        name: "plus"
                        tint: Theme.primary
                        HitArea {
                            anchors.fill: parent
                            anchors.margins: -8
                            onClicked: root.openUser(modelData)
                        }
                    }
                }
                HitArea {
                    anchors.fill: parent
                    anchors.rightMargin: 40
                    onClicked: root.openUser(modelData)
                }
            }

            Text {
                anchors.centerIn: parent
                visible: parent.count === 0
                text: root.showingHistory ? "История пуста" : "Никого не найдено"
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 14
                font.italic: false
            }
        }
    }
}
