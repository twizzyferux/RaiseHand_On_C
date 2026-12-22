import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal backRequested()
    signal openChatRequested()

    property var profile: ({})
    property bool muted: false
    property bool blocked: false
    property bool idCopied: false
    property string mediaTab: "media"
    property var shared: []

    function clipClock(ms) {
        const s = Math.max(0, Math.round(Number(ms) / 1000))
        return Math.floor(s / 60) + ":" + String(s % 60).padStart(2, "0")
    }

    function reload() {
        profile = App.chat.peerProfile(App.chat.activePeerId)
        const pid = App.session.publicId
        const peer = profile.publicId || App.chat.activePeerPublicId || ""
        blocked = peer.length > 0 && App.prefs.isBlocked(pid, peer)
        muted = App.prefs.isMuted(pid, App.chat.activePeerId)
        shared = App.chat.sharedWithPeer(mediaTab)
    }
    Component.onCompleted: reload()
    Connections {
        target: App.chat
        function onActivePeerChanged() { root.reload() }
    }
    Connections {
        target: App.prefs
        function onChanged() { root.reload() }
    }

    readonly property string displayName: profile.displayName || App.chat.activePeerName || "—"
    readonly property string handle: {
        const n = (profile.nickname || "").trim()
        if (n.length)
            return n.charAt(0) === "@" ? n : ("@" + n)
        return profile.publicId || App.chat.activePeerPublicId || ""
    }
    readonly property string schoolLine: {
        const s = (profile.schoolName || "").trim()
        const c = (profile.className || "").trim()
        if (s.length && c.length)
            return s + " · " + c
        return s || c
    }
    readonly property string about: {
        const s = profile.statusText || ""
        return s.length ? s : "Пока нет статуса"
    }

    function blockPeer() {
        const peer = profile.publicId || App.chat.activePeerPublicId
        if (!peer.length) return
        App.prefs.blockUser(App.session.publicId, peer, root.displayName)
        root.reload()
    }
    function unblockPeer() {
        const peer = profile.publicId || App.chat.activePeerPublicId
        if (!peer.length) return
        App.prefs.unblockUser(App.session.publicId, peer)
        root.reload()
    }
    function toggleMute() {
        App.prefs.setMuted(App.session.publicId, App.chat.activePeerId, !root.muted)
        root.reload()
    }

    Rectangle { anchors.fill: parent; color: Theme.bg }

    Flickable {
        visible: !PcBuild
        anchors.fill: parent
        contentWidth: width
        contentHeight: col.implicitHeight + 40
        clip: true

        Column {
            id: col
            width: parent.width
            spacing: 0
            topPadding: Theme.safeTop + 8
            leftPadding: Theme.pagePadding
            rightPadding: Theme.pagePadding
            bottomPadding: 24

            PageHeader {
                width: parent.width - Theme.pagePadding * 2
                title: "Профиль"
                onBackRequested: root.backRequested()
            }

            Item { height: 20; width: 1 }

            AvatarCircle {
                anchors.horizontalCenter: parent.horizontalCenter
                seed: profile.hideAvatar ? 0 : App.chat.activePeerId
                label: profile.hideAvatar ? "?" : root.displayName
                imageSource: profile.hideAvatar ? "" : (profile.avatarUrl || "")
                size: 96
            }

            Item { height: 14; width: 1 }

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: root.displayName
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 24
                font.bold: true
                font.italic: false
            }
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                visible: (profile.role || "") === "teacher"
                text: "Учитель"
                color: Theme.teacherTagText
                font.family: Theme.fontFamily
                font.pixelSize: 13
                font.bold: true
                font.italic: false
                topPadding: 4
            }
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                visible: root.blocked
                text: "В чёрном списке"
                color: Theme.danger
                font.family: Theme.fontFamily
                font.pixelSize: 13
                font.italic: false
                topPadding: 4
            }

            Item { height: 18; width: 1 }

            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 14
                Repeater {
                    model: [
                        { t: "Чат", a: "chats" },
                        { t: "mute", a: "mute" },
                        { t: "Поиск", a: "search" },
                        { t: "Ещё", a: "more" }
                    ]
                    delegate: Column {
                        spacing: 6
                        width: modelData.a === "mute" ? 88 : 64
                        KitIconButton {
                            anchors.horizontalCenter: parent.horizontalCenter
                            width: 52; height: 52
                            iconName: modelData.a === "mute" ? (root.muted ? "mute" : "bell") : modelData.a
                            iconSize: 22
                            onClicked: {
                                if (modelData.a === "chats")
                                    root.openChatRequested()
                                else if (modelData.a === "mute")
                                    root.toggleMute()
                                else if (modelData.a === "search") {
                                    App.chat.requestChatSearch()
                                    root.openChatRequested()
                                } else if (modelData.a === "more")
                                    moreMenu.open()
                            }
                        }
                        Text {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: modelData.a === "mute" ? (root.muted ? "Без звука" : "Звук") : modelData.t
                            color: Theme.muted
                            font.family: Theme.fontFamily
                            font.pixelSize: 12
                            font.italic: false
                        }
                    }
                }
            }

            Popup {
                id: moreMenu
                parent: Overlay.overlay
                modal: true
                dim: false
                focus: true
                closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
                padding: 8
                width: 248
                x: Math.round((parent ? parent.width - width : 0) / 2)
                y: Math.round(parent ? parent.height * 0.38 : 0)
                enter: Transition {
                    NumberAnimation { property: "opacity"; from: 0; to: 1; duration: Theme.anim(180); easing.type: Easing.OutCubic }
                    NumberAnimation { property: "scale"; from: 0.92; to: 1; duration: Theme.anim(220); easing.type: Easing.OutCubic }
                }
                exit: Transition {
                    NumberAnimation { property: "opacity"; to: 0; duration: Theme.anim(120) }
                }
                background: Rectangle {
                    radius: 22
                    color: Theme.dark ? "#E61A1822" : "#F7F4FA"
                    border.width: 1
                    border.color: Theme.dark ? "#33FFFFFF" : "#18000000"
                }
                Column {
                    width: parent.width
                    spacing: 2
                    Repeater {
                        model: [
                            { t: root.blocked ? "Разблокировать" : "Заблокировать", icon: "close", act: "block" },
                            { t: "Пожаловаться", icon: "eye-off", act: "report" }
                        ]
                        delegate: Rectangle {
                            width: parent.width
                            height: 48
                            radius: 14
                            color: moreHit.containsMouse || moreHit.pressed ? Theme.fieldBg : "transparent"
                            Row {
                                anchors.fill: parent
                                anchors.leftMargin: 12
                                anchors.rightMargin: 12
                                spacing: 12
                                SmoothImage {
                                    width: 22
                                    height: 22
                                    anchors.verticalCenter: parent.verticalCenter
                                    source: Theme.kit(modelData.icon, "idle")
                                    fillMode: Image.PreserveAspectFit
                                }
                                Text {
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: modelData.t
                                    color: Theme.ink
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 16
                                    font.weight: Font.DemiBold
                                }
                            }
                            MouseArea {
                                id: moreHit
                                anchors.fill: parent
                                hoverEnabled: false
                                onClicked: {
                                    moreMenu.close()
                                    if (modelData.act === "block")
                                        root.blocked ? root.unblockPeer() : root.blockPeer()
                                    else
                                        reportDialog.open()
                                }
                            }
                        }
                    }
                }
            }

            Item { height: 22; width: 1 }

            SoftCard {
                width: parent.width - Theme.pagePadding * 2
                height: idCol.implicitHeight + 28
                Column {
                    id: idCol
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.margins: 18
                    spacing: 14
                    Column {
                        spacing: 4
                        width: parent.width
                        Text {
                            text: "ID"
                            color: Theme.hint
                            font.family: Theme.fontFamily
                            font.pixelSize: 12
                            font.italic: false
                        }
                        Text {
                            text: profile.publicId || App.chat.activePeerPublicId || "—"
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 16
                            font.bold: true
                            font.italic: false
                        }
                        Text {
                            visible: (profile.publicId || App.chat.activePeerPublicId || "").length > 0
                            text: root.idCopied ? "Скопировано" : "Скопировать"
                            color: Theme.primary
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                            font.weight: Font.DemiBold
                            font.italic: false
                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -6
                                onClicked: {
                                    App.copyText(profile.publicId || App.chat.activePeerPublicId)
                                    root.idCopied = true
                                }
                            }
                        }
                    }
                    Rectangle { width: parent.width; height: 1; color: Theme.divider }
                    Column {
                        spacing: 4
                        width: parent.width
                        Text {
                            text: "О себе"
                            color: Theme.hint
                            font.family: Theme.fontFamily
                            font.pixelSize: 12
                            font.italic: false
                        }
                        Text {
                            width: parent.width
                            text: root.about
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 16
                            font.bold: true
                            font.italic: false
                            wrapMode: Text.WordWrap
                        }
                    }
                    Rectangle { width: parent.width; height: 1; color: Theme.divider; visible: (profile.contactValue || "").length > 0 }
                    Column {
                        spacing: 4
                        width: parent.width
                        visible: (profile.contactValue || "").length > 0
                        Text {
                            text: "Контакт"
                            color: Theme.hint
                            font.family: Theme.fontFamily
                            font.pixelSize: 12
                        }
                        Text {
                            width: parent.width
                            text: profile.contactValue || ""
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 16
                            font.bold: true
                            wrapMode: Text.WordWrap
                        }
                    }
                }
            }

            Item { height: 14; width: 1 }

            SoftCard {
                width: parent.width - Theme.pagePadding * 2
                height: mediaCol.implicitHeight + 24
                Column {
                    id: mediaCol
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.margins: 14
                    spacing: 12
                    Row {
                        spacing: 6
                        Repeater {
                            model: [
                                { id: "media", t: "Медиа" },
                                { id: "music", t: "Музыка" },
                                { id: "voice", t: "Голос" },
                                { id: "links", t: "Ссылки" }
                            ]
                            delegate: Rectangle {
                                width: Math.floor((mediaCol.width - 18) / 4)
                                height: 34
                                radius: 12
                                color: root.mediaTab === modelData.id ? Theme.primarySoft : Theme.fieldBg
                                Text {
                                    anchors.centerIn: parent
                                    text: modelData.t
                                    color: root.mediaTab === modelData.id ? Theme.primary : Theme.muted
                                    font.bold: root.mediaTab === modelData.id
                                    font.pixelSize: 13
                                    font.italic: false
                                }
                                HitArea {
                                    anchors.fill: parent
                                    onClicked: { root.mediaTab = modelData.id; root.reload() }
                                }
                            }
                        }
                    }
                    Text {
                        visible: root.shared.length === 0
                        text: root.mediaTab === "links" ? "Пока нет ссылок"
                              : (root.mediaTab === "music" ? "Пока нет музыки"
                                 : (root.mediaTab === "voice" ? "Пока нет голосовых" : "Пока нет фото"))
                        color: Theme.hint
                        font.family: Theme.fontFamily
                        font.pixelSize: 13
                        font.italic: false
                    }
                    Flow {
                        visible: root.mediaTab === "media" && root.shared.length > 0
                        width: parent.width
                        spacing: 4
                        Repeater {
                            model: root.shared
                            delegate: SmoothImage {
                                required property var modelData
                                width: Math.floor((mediaCol.width - 8) / 3)
                                height: width
                                fillMode: Image.PreserveAspectCrop
                                source: (modelData.kind || "") === "image" ? App.localFileUrl(modelData.path || "") : ""
                                visible: (modelData.kind || "") === "image"
                            }
                        }
                    }
                    Repeater {
                        model: root.mediaTab === "media" ? [] : root.shared
                        delegate: Item {
                            required property var modelData
                            width: mediaCol.width
                            height: (root.mediaTab === "voice" || root.mediaTab === "music") ? 40 : clipLabel.implicitHeight
                            property string path: modelData.path || ""
                            property bool active: path.length > 0 && App.chat.playingPath === path
                            property int dur: active && App.chat.playDurMs > 0
                                             ? App.chat.playDurMs
                                             : (root.mediaTab === "voice" ? App.chat.voiceFileMs(path) : 0)
                            property real ratio: dur > 0 ? Math.min(1, App.chat.playMs / dur) : 0

                            Text {
                                id: clipLabel
                                visible: root.mediaTab !== "voice" && root.mediaTab !== "music"
                                width: parent.width
                                text: modelData.text || ""
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: 14
                                wrapMode: Text.Wrap
                                maximumLineCount: 2
                                elide: Text.ElideRight
                            }

                            Item {
                                visible: root.mediaTab === "voice" || root.mediaTab === "music"
                                width: parent.width
                                height: 36

                                Rectangle {
                                    id: playCap
                                    width: 32
                                    height: 32
                                    radius: 16
                                    y: 2
                                    color: Theme.primary
                                    SmoothImage {
                                        anchors.centerIn: parent
                                        width: 15
                                        height: 15
                                        source: Theme.kit(active && App.chat.playing ? "pause" : "play", "onaccent")
                                        fillMode: Image.PreserveAspectFit
                                    }
                                    MouseArea {
                                        anchors.fill: parent
                                        onClicked: App.chat.togglePlay(path)
                                    }
                                }
                                Item {
                                    x: 40
                                    width: Math.max(48, parent.width - 96)
                                    height: 36
                                    Row {
                                        y: 7
                                        spacing: 2
                                        height: 22
                                        Repeater {
                                            model: 16
                                            delegate: Item {
                                                required property int index
                                                width: 3
                                                height: 22
                                                Rectangle {
                                                    anchors.horizontalCenter: parent.horizontalCenter
                                                    anchors.bottom: parent.bottom
                                                    width: 3
                                                    radius: 1.5
                                                    height: 6 + ((index * 3) % 6) * 2
                                                    color: (index / 16) < ratio ? Theme.primary : Theme.hint
                                                }
                                            }
                                        }
                                    }
                                    MouseArea {
                                        anchors.fill: parent
                                        onClicked: (mouse) => App.chat.seekPlay(path, mouse.x / Math.max(1, width))
                                    }
                                }
                                Text {
                                    anchors.right: parent.right
                                    y: 10
                                    width: 48
                                    horizontalAlignment: Text.AlignRight
                                    text: {
                                        if (active)
                                            return root.clipClock(App.chat.playMs)
                                        if (root.mediaTab === "voice") {
                                            const body = modelData.text || ""
                                            if (body.indexOf(":") > 0 && body.length <= 5)
                                                return body
                                            return root.clipClock(dur)
                                        }
                                        return modelData.text || "Музыка"
                                    }
                                    color: Theme.ink
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 12
                                    elide: Text.ElideRight
                                }
                            }
                        }
                    }
                }
            }

            Item { height: 14; width: 1 }

            SoftCard {
                visible: !profile.hideGroups
                width: parent.width - Theme.pagePadding * 2
                height: chatsCol.implicitHeight + 24
                Column {
                    id: chatsCol
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.margins: 16
                    spacing: 10
                    Text {
                        text: "Чаты с этим человеком"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: 15
                        font.bold: true
                        font.italic: false
                    }
                    Item {
                        width: parent.width
                        height: chatRow.implicitHeight
                        RowLayout {
                            id: chatRow
                            anchors.left: parent.left
                            anchors.right: parent.right
                            spacing: 10
                            AvatarCircle {
                                seed: App.chat.activePeerId
                                label: root.displayName
                                size: 40
                            }
                            Column {
                                Layout.fillWidth: true
                                spacing: 2
                                Text {
                                    text: "Личный чат"
                                    color: Theme.ink
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 15
                                    font.bold: true
                                    font.italic: false
                                }
                                Text {
                                    text: profile.city || profile.schoolName || "диалог"
                                    color: Theme.hint
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 12
                                    font.italic: false
                                }
                            }
                            Text {
                                text: ">"
                                color: Theme.hint
                                font.pixelSize: 18
                            }
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: root.openChatRequested()
                        }
                    }
                }
            }

            Item { height: 14; width: 1 }

            SoftCard {
                width: parent.width - Theme.pagePadding * 2
                height: actCol.implicitHeight + 16
                Column {
                    id: actCol
                    width: parent.width
                    topPadding: 8
                    bottomPadding: 8
                    SettingsNavRow {
                        title: root.blocked ? "Разблокировать" : "Заблокировать"
                        onClicked: root.blocked ? root.unblockPeer() : root.blockPeer()
                    }
                    SettingsNavRow {
                        title: "Пожаловаться и в чёрный список"
                        showDivider: false
                        onClicked: reportDialog.open()
                    }
                }
            }
        }
    }

    AppPopup {
        id: reportDialog
        anchors.centerIn: parent
        width: Math.min(parent.width - 48, 340)
        height: reportCol.implicitHeight + 28
        modal: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        background: Rectangle {
            radius: 18
            color: Theme.card
            border.color: Theme.stroke
            border.width: 1
        }
        Column {
            id: reportCol
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 16
            spacing: 12
            Text {
                width: parent.width
                text: "Пожаловаться"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 18
                font.weight: Font.DemiBold
                font.italic: false
            }
            Text {
                width: parent.width
                text: "Пользователь будет добавлен в чёрный список. Жалоба сохраняется локально и с компьютера не уходит."
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 14
                font.italic: false
                wrapMode: Text.WordWrap
            }
            Rectangle {
                width: parent.width
                height: 44
                radius: 14
                color: Theme.danger
                Text {
                    anchors.centerIn: parent
                    text: "Заблокировать"
                    color: "white"
                    font.family: Theme.fontFamily
                    font.pixelSize: 14
                    font.weight: Font.DemiBold
                    font.italic: false
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        const peer = profile.publicId || App.chat.activePeerPublicId
                        App.prefs.reportUser(App.session.publicId, peer, root.displayName, "abuse")
                        App.auth.sendReport(peer, "Жалоба", root.displayName)
                        root.blockPeer()
                        reportDialog.close()
                    }
                }
            }
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Отмена"
                color: Theme.primary
                font.family: Theme.fontFamily
                font.pixelSize: 14
                font.italic: false
                MouseArea { anchors.fill: parent; anchors.margins: -8; onClicked: reportDialog.close() }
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
                    text: "Профиль"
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
                    seed: profile.hideAvatar ? 0 : App.chat.activePeerId
                    label: profile.hideAvatar ? "?" : root.displayName
                    imageSource: profile.hideAvatar ? "" : (profile.avatarUrl || "")
                    size: 112
                }
            }

            Item { width: 1; height: 12 }

            Text {
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                leftPadding: 16
                rightPadding: 16
                text: root.displayName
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
                text: !App.online ? "ожидание сети" : (root.blocked ? "В чёрном списке" : (App.chat.activePeerStatus || "был(а) недавно"))
                color: root.blocked ? Theme.danger : Theme.primary
                font.family: Theme.fontFamily
                font.pixelSize: 13
                font.italic: false
            }

            Item { width: 1; height: 16 }

            Rectangle {
                x: 10
                width: parent.width - 20
                height: infoCol.implicitHeight + 8
                radius: 16
                color: Theme.card

                Column {
                    id: infoCol
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.topMargin: 4

                    Item {
                        visible: (profile.contactValue || "").length > 0
                        width: parent.width
                        height: visible ? 58 : 0
                        SmoothImage {
                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            width: 22
                            height: 22
                            source: Theme.kit("phone", "active")
                        }
                        Column {
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.leftMargin: 48
                            anchors.rightMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 1
                            Text {
                                width: parent.width
                                text: profile.contactValue || ""
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: 15
                                font.weight: Font.DemiBold
                                elide: Text.ElideRight
                            }
                            Text {
                                text: "Контакт"
                                color: Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                            }
                        }
                    }

                    Rectangle {
                        visible: (profile.contactValue || "").length > 0 && root.handle.length > 0
                        width: parent.width - 48
                        x: 48
                        height: 1
                        color: Theme.divider
                    }

                    Item {
                        visible: root.handle.length > 0
                        width: parent.width
                        height: visible ? 58 : 0
                        SmoothImage {
                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            width: 22
                            height: 22
                            source: Theme.kit("search", "active")
                        }
                        Column {
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.leftMargin: 48
                            anchors.rightMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 1
                            Text {
                                width: parent.width
                                text: root.handle
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: 15
                                font.weight: Font.DemiBold
                                elide: Text.ElideRight
                            }
                            Text {
                                text: root.idCopied ? "Скопировано" : "Имя пользователя"
                                color: root.idCopied ? Theme.primary : Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                            }
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                App.copyText(root.handle)
                                root.idCopied = true
                            }
                        }
                    }

                    Rectangle {
                        visible: root.schoolLine.length > 0
                        width: parent.width - 48
                        x: 48
                        height: 1
                        color: Theme.divider
                    }

                    Item {
                        visible: root.schoolLine.length > 0
                        width: parent.width
                        height: visible ? 58 : 0
                        SmoothImage {
                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            width: 22
                            height: 22
                            source: Theme.kit("groups", "active")
                        }
                        Column {
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.leftMargin: 48
                            anchors.rightMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 1
                            Text {
                                width: parent.width
                                text: root.schoolLine
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: 15
                                font.weight: Font.DemiBold
                                elide: Text.ElideRight
                            }
                            Text {
                                text: "Школа"
                                color: Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                            }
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
                            source: Theme.kit("bell", "active")
                        }
                        Text {
                            anchors.left: parent.left
                            anchors.leftMargin: 48
                            anchors.verticalCenter: parent.verticalCenter
                            text: "Уведомления"
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                            font.weight: Font.DemiBold
                        }
                        Rectangle {
                            anchors.right: parent.right
                            anchors.rightMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            width: 42
                            height: 24
                            radius: 12
                            color: root.muted ? Theme.fieldBg : Theme.primary
                            Rectangle {
                                width: 18
                                height: 18
                                radius: 9
                                anchors.verticalCenter: parent.verticalCenter
                                x: root.muted ? 3 : 21
                                color: "#FFFFFF"
                            }
                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked: root.toggleMute()
                            }
                        }
                    }
                }
            }

            Item { width: 1; height: 12 }

            Row {
                x: 10
                width: parent.width - 20
                spacing: 8
                Repeater {
                    model: [
                        { t: "Поиск", act: "find" },
                        { t: "Жалоба", act: "report" },
                        { t: root.blocked ? "Вернуть" : "Блок", act: "block" }
                    ]
                    delegate: Rectangle {
                        required property var modelData
                        width: (parent.width - 16) / 3
                        height: 36
                        radius: 12
                        color: modelData.act === "block" ? "#F8E4E6" : Theme.card
                        Text {
                            anchors.centerIn: parent
                            text: modelData.t
                            color: modelData.act === "block" ? Theme.danger : Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 13
                            font.weight: Font.DemiBold
                            font.italic: false
                        }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                if (modelData.act === "find") {
                                    App.chat.requestChatSearch()
                                    root.backRequested()
                                } else if (modelData.act === "report") {
                                    reportDialog.open()
                                } else {
                                    root.blocked ? root.unblockPeer() : root.blockPeer()
                                }
                            }
                        }
                    }
                }
            }

            Item { width: 1; height: 14 }

            Row {
                width: parent.width
                Repeater {
                    model: [
                        { id: "media", t: "Медиа" },
                        { id: "music", t: "Музыка" },
                        { id: "voice", t: "Голос" },
                        { id: "links", t: "Ссылки" }
                    ]
                    delegate: Item {
                        required property var modelData
                        readonly property bool on: root.mediaTab === modelData.id
                        width: pcCol.width / 4
                        height: 36
                        Text {
                            anchors.centerIn: parent
                            text: modelData.t
                            color: on ? Theme.primary : Theme.muted
                            font.family: Theme.fontFamily
                            font.pixelSize: 13
                            font.weight: on ? Font.DemiBold : Font.Medium
                            font.italic: false
                        }
                        Rectangle {
                            visible: on
                            anchors.bottom: parent.bottom
                            anchors.horizontalCenter: parent.horizontalCenter
                            width: parent.width * 0.55
                            height: 2
                            radius: 1
                            color: Theme.primary
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                root.mediaTab = modelData.id
                                root.reload()
                            }
                        }
                    }
                }
            }

            Item { width: 1; height: 10 }

            Text {
                visible: root.shared.length === 0
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: root.mediaTab === "links" ? "Пока нет ссылок"
                      : (root.mediaTab === "music" ? "Пока нет музыки"
                         : (root.mediaTab === "voice" ? "Пока нет голосовых" : "Пока нет фото"))
                color: Theme.hint
                font.family: Theme.fontFamily
                font.pixelSize: 13
            }

            Flow {
                visible: root.mediaTab === "media" && root.shared.length > 0
                x: 8
                width: parent.width - 16
                spacing: 3
                Repeater {
                    model: root.shared
                    delegate: SmoothImage {
                        required property var modelData
                        readonly property int cell: Math.floor((pcCol.width - 22) / 3)
                        width: cell
                        height: cell
                        fillMode: Image.PreserveAspectCrop
                        visible: (modelData.kind || "") === "image"
                        source: (modelData.kind || "") === "image" ? App.localFileUrl(modelData.path || "") : ""
                    }
                }
            }

            Column {
                visible: root.mediaTab !== "media" && root.shared.length > 0
                x: 12
                width: parent.width - 24
                spacing: 8
                Repeater {
                    model: root.shared
                    delegate: Text {
                        required property var modelData
                        width: parent.width
                        text: modelData.text || "Вложение"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: 14
                        wrapMode: Text.WordWrap
                        maximumLineCount: 2
                        elide: Text.ElideRight
                    }
                }
            }

            Item { width: 1; height: 18 }

            Text {
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: root.blocked ? "Разблокировать" : "Заблокировать"
                color: Theme.danger
                font.family: Theme.fontFamily
                font.pixelSize: 14
                font.weight: Font.DemiBold
                MouseArea {
                    anchors.fill: parent
                    anchors.margins: -6
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.blocked ? root.unblockPeer() : root.blockPeer()
                }
            }
        }
    }
}
