import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal backRequested()
    signal openChat(int peerId, string title)
    signal openGroup(int groupId, string title)

    property string mode: "chat" // chat | group
    property var accounts: []
    property var picked: ({})
    property string groupAvatar: ""
    property string note: ""

    function copyList(list) {
        const next = []
        const n = list ? list.length : 0
        for (let i = 0; i < n; ++i)
            next.push(list[i])
        return next
    }

    function reload() {
        accounts = copyList(App.auth.listAccounts(80))
    }
    Component.onCompleted: reload()

    function isPicked(id) { return !!root.picked[id] }
    function togglePick(id) {
        const next = Object.assign({}, root.picked)
        if (next[id])
            delete next[id]
        else
            next[id] = true
        picked = next
    }
    function pickedIds() {
        const ids = []
        for (const k in root.picked) {
            if (root.picked[k])
                ids.push(parseInt(k, 10))
        }
        return ids
    }

    function applyQuery(text) {
        const q = (text || "").trim()
        if (!q.length) {
            reload()
            return
        }
        accounts = copyList(App.auth.searchUsers(q, 40, root.mode !== "group"))
    }

    Rectangle { anchors.fill: parent; color: Theme.bg }

    Item {
        id: card
        anchors.fill: PcBuild ? undefined : parent
        anchors.centerIn: PcBuild ? parent : undefined
        width: PcBuild ? Math.min(560, parent.width - 80) : parent.width
        height: PcBuild ? Math.min(700, parent.height - 48) : parent.height
        Rectangle {
            visible: PcBuild
            anchors.fill: parent
            radius: 28
            color: Theme.card
            border.width: 1
            border.color: Theme.stroke
        }
    }

    PageHeader {
        id: header
        anchors.left: card.left
        anchors.right: card.right
        anchors.top: card.top
        anchors.leftMargin: Theme.pagePadding
        anchors.rightMargin: Theme.pagePadding
        anchors.topMargin: PcBuild ? 16 : Theme.safeTop
        title: (PcBuild || root.mode === "group") ? "Новая группа" : "Новый чат"
        onBackRequested: root.backRequested()
    }

    Flickable {
        id: flick
        anchors.left: card.left
        anchors.right: card.right
        anchors.top: header.bottom
        anchors.bottom: card.bottom
        contentWidth: width
        contentHeight: col.implicitHeight + 28
        clip: true

        Column {
            id: col
            width: flick.width
            leftPadding: 16
            rightPadding: 16
            topPadding: 8
            bottomPadding: 24
            spacing: 12

            Row {
                visible: root.mode === "group"
                width: parent.width
                spacing: 8
                PillField {
                    id: joinCode
                    width: parent.width - 120
                    height: 44
                    placeholderText: "Код группы"
                }
                Rectangle {
                    width: 108
                    height: 44
                    radius: 14
                    color: Theme.primary
                    Text {
                        anchors.centerIn: parent
                        text: "Войти"
                        color: "white"
                        font.family: Theme.fontFamily
                        font.pixelSize: 14
                    }
                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            if (App.chat.joinGroup(joinCode.text))
                                root.note = "Вы в группе"
                            else
                                root.note = App.chat.lastError
                        }
                    }
                }
            }

            Row {
                visible: !PcBuild
                spacing: 8
                Repeater {
                    model: [
                        { id: "chat", label: "Личный" },
                        { id: "group", label: "Группа" }
                    ]
                    delegate: Rectangle {
                        height: 36
                        width: chip.implicitWidth + 24
                        radius: 12
                        color: root.mode === modelData.id ? Theme.card : Theme.fieldBg
                        border.width: root.mode === modelData.id ? 1.5 : 0
                        border.color: Theme.primary
                        Text {
                            id: chip
                            anchors.centerIn: parent
                            text: modelData.label
                            color: root.mode === modelData.id ? Theme.primary : Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 14
                            font.italic: false
                        }
                        HitArea {
                            anchors.fill: parent
                            onClicked: {
                                root.mode = modelData.id
                                root.note = ""
                                query.text = ""
                                root.reload()
                            }
                        }
                    }
                }
            }

            Column {
                width: parent.width - 32
                visible: !PcBuild && root.mode === "chat"
                spacing: 10
                Text {
                    text: "Новый контакт"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 15
                    font.weight: Font.DemiBold
                }
                Rectangle {
                    width: parent.width
                    height: 52
                    radius: 16
                    color: Theme.fieldBg
                    TextField {
                        id: contactAddress
                        anchors.fill: parent
                        anchors.leftMargin: 14
                        anchors.rightMargin: 14
                        placeholderText: "Телефон или почта"
                        color: Theme.ink
                        placeholderTextColor: Theme.hint
                        font.family: Theme.fontFamily
                        font.pixelSize: 15
                        font.italic: false
                        verticalAlignment: TextInput.AlignVCenter
                        background: Item {}
                    }
                }
                Rectangle {
                    width: parent.width
                    height: 52
                    radius: 16
                    color: Theme.fieldBg
                    TextField {
                        id: contactAlias
                        anchors.fill: parent
                        anchors.leftMargin: 14
                        anchors.rightMargin: 14
                        placeholderText: "Как записать"
                        color: Theme.ink
                        placeholderTextColor: Theme.hint
                        font.family: Theme.fontFamily
                        font.pixelSize: 15
                        font.italic: false
                        verticalAlignment: TextInput.AlignVCenter
                        background: Item {}
                    }
                }
                Rectangle {
                    width: parent.width
                    height: 48
                    radius: 16
                    color: Theme.primary
                    Text {
                        anchors.centerIn: parent
                        text: "Добавить контакт"
                        color: Theme.primaryText
                        font.family: Theme.fontFamily
                        font.pixelSize: 16
                        font.weight: Font.DemiBold
                    }
                    HitArea {
                        anchors.fill: parent
                        onClicked: {
                            const id = App.auth.addContactByAddress(contactAddress.text, contactAlias.text)
                            if (id > 0) {
                                const title = contactAlias.text.trim()
                                App.chat.refreshChats()
                                App.chat.openChat(id, title)
                                root.openChat(id, title)
                            } else {
                                root.note = App.auth.lastError || "Не удалось добавить контакт"
                            }
                        }
                    }
                }
            }

            Column {
                width: parent.width - 32
                visible: PcBuild || root.mode === "group"
                spacing: 10
                GridLayout {
                    width: parent.width
                    columns: PcBuild ? 2 : 1
                    columnSpacing: 16
                    rowSpacing: 10
                    Item {
                        Layout.row: 0
                        Layout.column: 0
                        Layout.rowSpan: PcBuild ? 2 : 1
                        Layout.preferredWidth: PcBuild ? 96 : parent.width
                        Layout.preferredHeight: PcBuild ? 120 : 112
                        Layout.fillWidth: !PcBuild
                        AvatarCircle {
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.top: parent.top
                            seed: 7
                            label: groupTitle.text.length ? groupTitle.text : "Г"
                            imageSource: root.groupAvatar
                            size: PcBuild ? 72 : 96
                        }
                        Text {
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.bottom
                            text: root.groupAvatar.length ? "Изменить фото" : "Фото"
                            color: Theme.primary
                            font.family: Theme.fontFamily
                            font.pixelSize: 13
                            font.weight: Font.DemiBold
                        }
                        HitArea { anchors.fill: parent; onClicked: avatarDialog.open() }
                    }
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 52
                        Layout.row: PcBuild ? 0 : 1
                        Layout.column: PcBuild ? 1 : 0
                        radius: 16
                        color: Theme.fieldBg
                        TextField {
                            id: groupTitle
                            anchors.fill: parent
                            anchors.leftMargin: 14
                            anchors.rightMargin: 14
                            placeholderText: "Название группы"
                            color: Theme.ink
                            placeholderTextColor: Theme.hint
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                            font.italic: false
                            verticalAlignment: TextInput.AlignVCenter
                            background: Item {}
                        }
                    }
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: PcBuild ? 72 : 88
                        Layout.row: PcBuild ? 1 : 2
                        Layout.column: PcBuild ? 1 : 0
                        radius: 16
                        color: Theme.fieldBg
                        TextArea {
                            id: groupAbout
                            anchors.fill: parent
                            anchors.margins: 10
                            placeholderText: "Описание"
                            color: Theme.ink
                            placeholderTextColor: Theme.hint
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                            font.italic: false
                            wrapMode: TextArea.Wrap
                            background: Item {}
                        }
                    }
                }
                Text {
                    text: "Пригласить"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 15
                    font.weight: Font.DemiBold
                }
            }

            Rectangle {
                width: parent.width - 32
                height: 52
                radius: 16
                color: Theme.fieldBg
                TextField {
                    id: query
                    anchors.fill: parent
                    anchors.leftMargin: 14
                    anchors.rightMargin: 14
                    placeholderText: (PcBuild || root.mode === "group") ? "Имя или ID" : "Имя, ник или ID"
                    color: Theme.ink
                    placeholderTextColor: Theme.hint
                    font.family: Theme.fontFamily
                    font.pixelSize: 15
                    font.italic: false
                    verticalAlignment: TextInput.AlignVCenter
                    background: Item {}
                    onTextChanged: root.applyQuery(text)
                }
            }

            Text {
                visible: root.note.length > 0
                width: parent.width - 32
                text: root.note
                color: Theme.danger
                font.family: Theme.fontFamily
                font.pixelSize: 13
                wrapMode: Text.WordWrap
            }

            Repeater {
                model: root.accounts
                delegate: Item {
                    width: col.width - 32
                    height: 64
                    required property var modelData
                    Row {
                        anchors.fill: parent
                        spacing: 12
                        AvatarCircle {
                            anchors.verticalCenter: parent.verticalCenter
                            seed: modelData.userId
                            label: modelData.displayName
                            imageSource: modelData.avatarUrl || ""
                            size: 48
                        }
                        Column {
                            anchors.verticalCenter: parent.verticalCenter
                            width: parent.width - ((PcBuild || root.mode === "group") ? 96 : 70)
                            spacing: 2
                            Text {
                                width: parent.width
                                text: modelData.displayName
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: 16
                                font.weight: Font.DemiBold
                                elide: Text.ElideRight
                            }
                            Text {
                                width: parent.width
                                text: (PcBuild || root.mode === "group")
                                      ? ("ID " + modelData.publicId)
                                      : ((modelData.role === "admin" ? "Админ · " : (modelData.role === "teacher" ? "Учитель · " : ""))
                                         + ("@" + (modelData.nickname || modelData.publicId)))
                                color: Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: 13
                                elide: Text.ElideRight
                            }
                        }
                            Rectangle {
                            visible: PcBuild || root.mode === "group"
                            anchors.verticalCenter: parent.verticalCenter
                            width: 22
                            height: 22
                            radius: 11
                            color: root.isPicked(modelData.userId) ? Theme.primary : "transparent"
                            border.width: root.isPicked(modelData.userId) ? 0 : 1.5
                            border.color: Theme.muted
                            AccentGlyph {
                                anchors.centerIn: parent
                                visible: root.isPicked(modelData.userId)
                                width: 14
                                height: 14
                                name: "check"
                                tint: Theme.primaryText
                            }
                        }
                    }
                    HitArea {
                        anchors.fill: parent
                        onClicked: {
                            if (PcBuild || root.mode === "group") {
                                root.togglePick(modelData.userId)
                                return
                            }
                            App.auth.addContactByPublicId(modelData.publicId)
                            App.chat.openChat(modelData.userId, modelData.displayName)
                            root.openChat(modelData.userId, modelData.displayName)
                        }
                    }
                }
            }

            Text {
                visible: root.accounts.length === 0
                text: "Никого не найдено"
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 14
            }

            Text {
                visible: PcBuild || root.mode === "group"
                width: parent.width - 32
                wrapMode: Text.WordWrap
                text: "Группа создаётся на сервере. Код приглашения будет в карточке группы."
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 13
                font.italic: false
            }

            Rectangle {
                visible: PcBuild || root.mode === "group"
                width: parent.width - 32
                height: 52
                radius: 16
                color: Theme.primary
                Text {
                    anchors.centerIn: parent
                    text: "Создать группу"
                    color: Theme.primaryText
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                }
                HitArea {
                    anchors.fill: parent
                    onClicked: {
                        const id = App.chat.createGroup(
                            groupTitle.text, groupAbout.text, root.groupAvatar, root.pickedIds())
                        if (id > 0)
                            root.openGroup(id, groupTitle.text.trim())
                        else
                            root.note = App.chat.lastError || "Не удалось создать группу"
                    }
                }
            }
        }
    }

    FileDialog {
        id: avatarDialog
        title: "Аватар группы"
        nameFilters: ["Изображения (*.png *.jpg *.jpeg *.webp)"]
        onAccepted: root.groupAvatar = selectedFile.toString()
    }
}
