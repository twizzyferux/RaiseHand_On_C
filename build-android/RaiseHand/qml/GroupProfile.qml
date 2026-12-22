import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal backRequested()
    signal questionsRequested()

    property int rev: 0
    property string note: ""
    property bool editing: false
    property var picked: ({})
    property var members: []
    property var invites: []
    readonly property var profile: (root.rev, App.chat.groupProfile())

    function reloadPeople() {
        members = App.chat.listGroupMembers()
        invites = App.chat.listInviteCandidates()
    }
    function loadDrafts() {
        const card = App.chat.groupProfile()
        const name = App.chat.activePeerName
        const about = (card && card.about) ? card.about : ""
        titleField.text = name
        aboutField.text = about
        pcTitle.text = name
        pcAbout.text = about
        reloadPeople()
    }
    Component.onCompleted: loadDrafts()
    Connections {
        target: App.chat
        function onActivePeerChanged() {
            root.editing = false
            root.note = ""
            root.loadDrafts()
        }
    }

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

    Rectangle { anchors.fill: parent; color: Theme.bg }

    Flickable {
        id: flick
        visible: !PcBuild
        anchors.fill: parent
        contentWidth: width
        contentHeight: col.implicitHeight + 28
        clip: true

        Column {
            id: col
            width: flick.width
            leftPadding: Theme.pagePadding
            rightPadding: Theme.pagePadding
            topPadding: Theme.pagePadding
            spacing: 14

            PageHeader {
                width: parent.width - parent.leftPadding - parent.rightPadding
                title: "Группа"
                onBackRequested: root.backRequested()
            }

            Item {
                width: parent.width - parent.leftPadding - parent.rightPadding
                height: 96
                AvatarCircle {
                    anchors.horizontalCenter: parent.horizontalCenter
                    seed: App.chat.activeGroupId
                    label: App.chat.activePeerName
                    imageSource: (root.profile && root.profile.avatarUrl) ? root.profile.avatarUrl : ""
                    size: 96
                }
            }
            Item {
                width: parent.width - parent.leftPadding - parent.rightPadding
                height: 24
                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    text: (root.profile && root.profile.avatarUrl) ? "Сменить фото" : "Фото группы"
                    color: Theme.primary
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                }
                HitArea {
                    anchors.fill: parent
                    onClicked: avatarDialog.open()
                }
            }
            Item {
                visible: root.profile && (root.profile.avatarUrl || "").length > 0
                width: parent.width - parent.leftPadding - parent.rightPadding
                height: visible ? 24 : 0
                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    text: "Убрать фото"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                }
                HitArea {
                    anchors.fill: parent
                    onClicked: {
                        if (App.chat.setGroupAvatar("")) {
                            root.rev++
                            root.reloadPeople()
                            root.note = "Фото убрано"
                        } else {
                            root.note = App.chat.lastError
                        }
                    }
                }
            }
            Text {
                width: parent.width - parent.leftPadding - parent.rightPadding
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                text: "Фото группы остаётся на этом компьютере."
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 14
            }

            Rectangle {
                width: parent.width - parent.leftPadding - parent.rightPadding
                height: 52
                radius: 16
                color: Theme.fieldBg
                TextField {
                    id: titleField
                    anchors.fill: parent
                    anchors.leftMargin: 14
                    anchors.rightMargin: 14
                    placeholderText: "Название группы"
                    color: Theme.ink
                    placeholderTextColor: Theme.hint
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.italic: false
                    verticalAlignment: TextInput.AlignVCenter
                    background: Item {}
                }
            }
            Rectangle {
                width: parent.width - parent.leftPadding - parent.rightPadding
                height: 88
                radius: 16
                color: Theme.fieldBg
                TextField {
                    id: aboutField
                    anchors.fill: parent
                    anchors.margins: 12
                    placeholderText: "Описание"
                    wrapMode: Text.Wrap
                    color: Theme.ink
                    placeholderTextColor: Theme.hint
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.italic: false
                    background: Item {}
                }
            }
            Rectangle {
                width: parent.width - parent.leftPadding - parent.rightPadding
                height: 48
                radius: 16
                color: Theme.primary
                Text {
                    anchors.centerIn: parent
                    text: "Сохранить"
                    color: Theme.primaryText
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                }
                HitArea {
                    anchors.fill: parent
                    onClicked: {
                        if (App.chat.updateGroup(titleField.text, aboutField.text)) {
                            root.rev++
                            root.loadDrafts()
                            root.note = "Группа обновлена"
                        } else {
                            root.note = App.chat.lastError
                        }
                    }
                }
            }
            Text {
                width: parent.width - parent.leftPadding - parent.rightPadding
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                text: "Состав группы с сервера не приходит."
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 14
            }
            Text {
                visible: root.note.length > 0
                width: parent.width - parent.leftPadding - parent.rightPadding
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                text: root.note
                color: Theme.primary
                font.family: Theme.fontFamily
                font.pixelSize: 14
            }

            SoftCard {
                width: parent.width - parent.leftPadding - parent.rightPadding
                visible: root.members.length > 0
                height: visible ? memberCol.implicitHeight + 24 : 0
                Column {
                    id: memberCol
                    width: parent.width - 32
                    x: 16
                    y: 12
                    spacing: 8
                    Text {
                        width: parent.width
                        visible: App.chat.groupInviteCode.length > 0
                        text: "Код приглашения: " + App.chat.groupInviteCode
                        color: Theme.primary
                        font.family: Theme.fontFamily
                        font.pixelSize: 16
                        font.bold: true
                    }
                    Text {
                        width: parent.width
                        text: "Участники"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: 16
                        font.bold: true
                    }
                    Repeater {
                        model: root.members
                        Text {
                            required property var modelData
                            width: memberCol.width
                            text: modelData.displayName || ""
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                        }
                    }
                }
            }

            Text {
                visible: root.invites.length > 0
                width: parent.width - parent.leftPadding - parent.rightPadding
                text: "Пригласить ещё"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 18
                font.bold: true
            }
            Repeater {
                id: inviteRep
                model: root.invites
                delegate: Rectangle {
                    required property var modelData
                    width: col.width - col.leftPadding - col.rightPadding
                    height: 52
                    radius: 14
                    color: root.isPicked(modelData.userId) ? Theme.card : Theme.fieldBg
                    border.width: root.isPicked(modelData.userId) ? 1.5 : 0
                    border.color: Theme.ink
                    Row {
                        anchors.fill: parent
                        anchors.leftMargin: 12
                        anchors.rightMargin: 12
                        spacing: 12
                        Text {
                            anchors.verticalCenter: parent.verticalCenter
                            width: parent.width - 28
                            text: modelData.displayName
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 16
                            elide: Text.ElideRight
                        }
                        AccentGlyph {
                            anchors.verticalCenter: parent.verticalCenter
                            visible: root.isPicked(modelData.userId)
                            width: 18
                            height: 18
                            name: "check"
                            tint: Theme.primary
                        }
                    }
                    HitArea {
                        anchors.fill: parent
                        onClicked: root.togglePick(modelData.userId)
                    }
                }
            }
            Rectangle {
                visible: root.invites.length > 0
                width: parent.width - parent.leftPadding - parent.rightPadding
                height: 48
                radius: 16
                color: Theme.primary
                Text {
                    anchors.centerIn: parent
                    text: "Пригласить"
                    color: Theme.primaryText
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                }
                HitArea {
                    anchors.fill: parent
                    onClicked: {
                        const ids = root.pickedIds()
                        if (!ids.length) {
                            root.note = "Выберите, кого пригласить"
                            return
                        }
                        const added = App.chat.inviteGroupMembers(ids)
                        root.picked = ({})
                        root.rev++
                        root.loadDrafts()
                        root.note = added > 0 ? "Человек добавлен в группу" : "Эти люди уже в группе"
                    }
                }
            }
            Text {
                visible: root.invites.length > 0
                width: parent.width - parent.leftPadding - parent.rightPadding
                wrapMode: Text.WordWrap
                text: "Приглашённый сразу увидит эту группу у себя."
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 13
            }

            SoftCard {
                width: parent.width - parent.leftPadding - parent.rightPadding
                height: 64
                Item {
                    anchors.fill: parent
                    anchors.leftMargin: 16
                    anchors.rightMargin: 16
                    Text {
                        anchors.left: parent.left
                        anchors.right: questionsLink.left
                        anchors.rightMargin: 8
                        anchors.verticalCenter: parent.verticalCenter
                        text: "Вопросы " + App.chat.questionsCount
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: 16
                        font.bold: true
                        elide: Text.ElideRight
                    }
                    Text {
                        id: questionsLink
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        text: "Смотреть"
                        color: Theme.primary
                        font.family: Theme.fontFamily
                        font.pixelSize: 14
                        font.bold: true
                    }
                }
                HitArea { anchors.fill: parent; onClicked: root.questionsRequested() }
            }
        }
    }

    Flickable {
        visible: PcBuild
        anchors.fill: parent
        contentWidth: width
        contentHeight: pcCol.implicitHeight + 28
        clip: true

        Column {
            id: pcCol
            width: parent.width
            spacing: 0

            Item {
                width: parent.width
                height: 52
                Text {
                    anchors.centerIn: parent
                    text: "Группа"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                    font.italic: false
                }
                AccentGlyph {
                    anchors.right: parent.right
                    anchors.rightMargin: 16
                    anchors.verticalCenter: parent.verticalCenter
                    width: 18
                    height: 18
                    name: "close"
                    tint: Theme.muted
                    MouseArea {
                        anchors.fill: parent
                        anchors.margins: -10
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.backRequested()
                    }
                }
            }

            Item {
                width: parent.width
                height: 112
                AvatarCircle {
                    anchors.horizontalCenter: parent.horizontalCenter
                    seed: App.chat.activeGroupId
                    label: App.chat.activePeerName
                    imageSource: (root.profile && root.profile.avatarUrl) ? root.profile.avatarUrl : ""
                    size: 112
                }
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: avatarDialog.open()
                }
            }

            Item { width: 1; height: 12 }

            Text {
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                leftPadding: 16
                rightPadding: 16
                text: App.chat.activePeerName
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 20
                font.weight: Font.DemiBold
                font.italic: false
                wrapMode: Text.WordWrap
            }
            Text {
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                topPadding: 4
                text: {
                    const n = (root.profile && root.profile.members) ? root.profile.members : root.members.length
                    const n10 = n % 10
                    const n100 = n % 100
                    const word = (n10 === 1 && n100 !== 11) ? "участник"
                        : (n10 >= 2 && n10 <= 4 && (n100 < 12 || n100 > 14)) ? "участника"
                        : "участников"
                    return n + " " + word
                }
                color: Theme.primary
                font.family: Theme.fontFamily
                font.pixelSize: 13
                font.italic: false
            }

            Item { width: 1; height: 16 }

            Rectangle {
                x: 10
                width: parent.width - 20
                height: pcInfo.implicitHeight + 8
                radius: 16
                color: Theme.card
                Column {
                    id: pcInfo
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.topMargin: 4

                    Item {
                        width: parent.width
                        height: root.editing ? 148 : 58
                        SmoothImage {
                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 16
                            width: 22
                            height: 22
                            source: Theme.kit("groups", "active")
                        }
                        Column {
                            visible: !root.editing
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.leftMargin: 48
                            anchors.rightMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 1
                            Text {
                                width: parent.width
                                text: (root.profile && root.profile.about) ? root.profile.about : "Пока без описания"
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: 15
                                font.weight: Font.DemiBold
                                elide: Text.ElideRight
                            }
                            Text {
                                text: "О группе"
                                color: Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                            }
                        }
                        Column {
                            visible: root.editing
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.leftMargin: 48
                            anchors.rightMargin: 10
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 6
                            Rectangle {
                                width: parent.width
                                height: 36
                                radius: 10
                                color: Theme.fieldBg
                                TextField {
                                    id: pcTitle
                                    anchors.fill: parent
                                    anchors.leftMargin: 10
                                    anchors.rightMargin: 10
                                    color: Theme.ink
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 14
                                    verticalAlignment: TextInput.AlignVCenter
                                    background: Item {}
                                }
                            }
                            Rectangle {
                                width: parent.width
                                height: 56
                                radius: 10
                                color: Theme.fieldBg
                                TextField {
                                    id: pcAbout
                                    anchors.fill: parent
                                    anchors.margins: 8
                                    wrapMode: Text.Wrap
                                    color: Theme.ink
                                    placeholderText: "Описание"
                                    placeholderTextColor: Theme.hint
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 14
                                    background: Item {}
                                }
                            }
                        }
                        MouseArea {
                            visible: !root.editing
                            anchors.fill: parent
                            onClicked: root.editing = true
                        }
                    }

                    Rectangle {
                        width: parent.width - 48
                        x: 48
                        height: 1
                        color: Theme.divider
                    }

                    Item {
                        width: parent.width
                        height: 54
                        SmoothImage {
                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            width: 22
                            height: 22
                            source: Theme.kit("faq", "active")
                        }
                        Text {
                            anchors.left: parent.left
                            anchors.leftMargin: 48
                            anchors.verticalCenter: parent.verticalCenter
                            text: "Вопросы"
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                            font.weight: Font.DemiBold
                        }
                        Text {
                            anchors.right: parent.right
                            anchors.rightMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            text: String(App.chat.questionsCount)
                            color: Theme.primary
                            font.family: Theme.fontFamily
                            font.pixelSize: 14
                            font.weight: Font.DemiBold
                        }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: root.questionsRequested()
                        }
                    }
                }
            }

            Item { width: 1; height: 12 }

            Row {
                x: 10
                spacing: 8
                Rectangle {
                    width: (pcCol.width - 28) / 2
                    height: 40
                    radius: 12
                    color: root.editing ? Theme.primary : Theme.card
                    Text {
                        anchors.centerIn: parent
                        text: root.editing ? "Сохранить" : "Изменить"
                        color: root.editing ? Theme.primaryText : Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: 14
                        font.weight: Font.DemiBold
                    }
                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            if (!root.editing) {
                                root.editing = true
                                return
                            }
                            if (App.chat.updateGroup(pcTitle.text, pcAbout.text)) {
                                root.editing = false
                                root.rev++
                                root.loadDrafts()
                                root.note = "Группа обновлена"
                            } else {
                                root.note = App.chat.lastError
                            }
                        }
                    }
                }
                Rectangle {
                    width: (pcCol.width - 28) / 2
                    height: 40
                    radius: 12
                    color: Theme.card
                    Text {
                        anchors.centerIn: parent
                        text: (root.profile && root.profile.avatarUrl) ? "Сменить фото" : "Фото"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: 14
                        font.weight: Font.DemiBold
                    }
                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: avatarDialog.open()
                    }
                }
            }

            Text {
                visible: root.note.length > 0
                width: parent.width
                leftPadding: 16
                rightPadding: 16
                topPadding: 10
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                text: root.note
                color: Theme.primary
                font.family: Theme.fontFamily
                font.pixelSize: 13
            }

            Item { width: 1; height: 18 }

            Text {
                width: parent.width
                leftPadding: 16
                rightPadding: 16
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
                text: App.chat.groupInviteCode.length > 0
                      ? ("Код приглашения: " + App.chat.groupInviteCode)
                      : "Код приглашения загружается"
                color: Theme.primary
                font.family: Theme.fontFamily
                font.pixelSize: 16
                font.bold: true
            }

            Column {
                id: peopleCol
                readonly property real rowWidth: width - leftPadding - rightPadding
                width: parent.width
                spacing: 8
                leftPadding: 10
                rightPadding: 10

                Text {
                    visible: root.members.length > 0
                    width: peopleCol.rowWidth
                    text: "Участники"
                    color: Theme.muted
                    font.family: Theme.fontFamily
                    font.pixelSize: 12
                    font.weight: Font.DemiBold
                }
                Repeater {
                    model: root.members
                    delegate: Rectangle {
                        required property var modelData
                        width: peopleCol.rowWidth
                        height: 56
                        radius: 14
                        color: Theme.card
                        AvatarCircle {
                            anchors.left: parent.left
                            anchors.leftMargin: 8
                            anchors.verticalCenter: parent.verticalCenter
                            size: 36
                            seed: modelData.userId || 0
                            label: modelData.displayName || ""
                            imageSource: modelData.avatarUrl || ""
                        }
                        Column {
                            anchors.left: parent.left
                            anchors.leftMargin: 52
                            anchors.right: parent.right
                            anchors.rightMargin: 10
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 1
                            Text {
                                width: parent.width
                                text: modelData.displayName || ""
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: 15
                                font.weight: Font.DemiBold
                                elide: Text.ElideRight
                            }
                            Text {
                                width: parent.width
                                text: modelData.status || "был(а) недавно"
                                color: modelData.online ? Theme.primary : Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                                elide: Text.ElideRight
                            }
                        }
                    }
                }

                Item { width: 1; height: root.invites.length > 0 ? 8 : 0 }
                Text {
                    visible: root.invites.length > 0
                    width: peopleCol.rowWidth
                    text: "Пригласить ещё"
                    color: Theme.muted
                    font.family: Theme.fontFamily
                    font.pixelSize: 12
                    font.weight: Font.DemiBold
                }
                Repeater {
                    model: root.invites
                    delegate: Rectangle {
                        required property var modelData
                        width: peopleCol.rowWidth
                        height: 56
                        radius: 14
                        color: root.isPicked(modelData.userId) ? Theme.primarySoft : Theme.card
                        AvatarCircle {
                            anchors.left: parent.left
                            anchors.leftMargin: 8
                            anchors.verticalCenter: parent.verticalCenter
                            size: 36
                            seed: modelData.userId || 0
                            label: modelData.displayName || ""
                            imageSource: modelData.avatarUrl || ""
                        }
                        Column {
                            anchors.left: parent.left
                            anchors.right: pickMark.left
                            anchors.leftMargin: 52
                            anchors.rightMargin: 8
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 1
                            Text {
                                width: parent.width
                                text: modelData.displayName || ""
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: 15
                                font.weight: Font.DemiBold
                                elide: Text.ElideRight
                            }
                            Text {
                                width: parent.width
                                text: modelData.status || "был(а) недавно"
                                color: modelData.online ? Theme.primary : Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                                elide: Text.ElideRight
                            }
                        }
                        AccentGlyph {
                            id: pickMark
                            anchors.right: parent.right
                            anchors.rightMargin: 12
                            anchors.verticalCenter: parent.verticalCenter
                            visible: root.isPicked(modelData.userId)
                            width: 16
                            height: 16
                            name: "check"
                            tint: Theme.primary
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: root.togglePick(modelData.userId)
                        }
                    }
                }
                Rectangle {
                    visible: root.invites.length > 0
                    width: peopleCol.rowWidth
                    height: visible ? 40 : 0
                    radius: 12
                    color: Theme.primary
                    Text {
                        anchors.centerIn: parent
                        text: "Пригласить"
                        color: Theme.primaryText
                        font.family: Theme.fontFamily
                        font.pixelSize: 14
                        font.weight: Font.DemiBold
                    }
                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            const ids = root.pickedIds()
                            if (!ids.length) {
                                root.note = "Выберите, кого пригласить"
                                return
                            }
                            const added = App.chat.inviteGroupMembers(ids)
                            root.picked = ({})
                            root.rev++
                            root.loadDrafts()
                            root.note = added > 0 ? "Человек добавлен в группу" : "Эти люди уже в группе"
                        }
                    }
                }
                Text {
                    visible: root.invites.length > 0
                    width: peopleCol.rowWidth
                    wrapMode: Text.WordWrap
                    text: "Приглашённый сразу увидит эту группу у себя."
                    color: Theme.muted
                    font.family: Theme.fontFamily
                    font.pixelSize: 12
                }
            }
        }
    }

    FileDialog {
        id: avatarDialog
        title: "Фото группы"
        nameFilters: ["Изображения (*.png *.jpg *.jpeg *.webp)"]
        onAccepted: {
            if (App.chat.setGroupAvatar(selectedFile.toString())) {
                root.rev++
                root.reloadPeople()
                root.note = "Фото обновлено"
            } else {
                root.note = App.chat.lastError
            }
        }
    }
}
