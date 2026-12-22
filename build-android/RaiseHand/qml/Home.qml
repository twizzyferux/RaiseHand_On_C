import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal openChat(int peerId, string title)
    signal newChatRequested(string mode)
    signal logoutRequested()
    signal backToWelcome()

    property string tab: "chats"
    property string side: ""
    signal openProfile()
    signal openQuestions()
    readonly property bool chatOpen: App.chat.activeIsGroup || App.chat.activePeerId !== 0
    readonly property real listW: PcBuild ? Math.round(Math.min(380, Math.max(280, width * 0.30))) : width
    readonly property real sideW: PcBuild ? Math.round(Math.min(340, Math.max(260, width * 0.26))) : 0
    onChatOpenChanged: if (!chatOpen) side = ""

    function dismiss() {
        if (tab === "settings" && !settingsPage.atRoot) {
            settingsPage.popOne()
            return true
        }
        if (side.length > 0) {
            side = ""
            return true
        }
        return false
    }

    Rectangle { anchors.fill: parent; color: Theme.bg }

    Item {
        id: listPane
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.right: PcBuild ? undefined : parent.right
        width: root.listW

        Rectangle {
            anchors.fill: parent
            visible: PcBuild
            color: Theme.dark ? "#17161C" : "#FFFFFF"
        }

        Item {
            id: sideHead
            visible: PcBuild
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            height: 58

            AvatarCircle {
                visible: root.tab !== "settings"
                anchors.left: parent.left
                anchors.leftMargin: 12
                anchors.top: parent.top
                anchors.topMargin: 11
                size: 36
                seed: App.session.userId
                label: App.session.displayName
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        if (root.tab === "settings") {
                            settingsDesk.popToRoot()
                            root.tab = "chats"
                        } else {
                            settingsDesk.popToRoot()
                            root.tab = "settings"
                        }
                    }
                }
            }

            Text {
                visible: root.tab === "settings"
                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.right: sideWait.left
                anchors.rightMargin: 8
                anchors.verticalCenter: parent.verticalCenter
                text: "Настройки"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 16
                font.weight: Font.DemiBold
                font.italic: false
                elide: Text.ElideRight
            }
            NetWait {
                id: sideWait
                anchors.right: root.tab === "settings" ? settingsClose.left : parent.right
                anchors.rightMargin: root.tab === "settings" ? 8 : 12
                anchors.verticalCenter: parent.verticalCenter
            }
            AccentGlyph {
                id: settingsClose
                visible: root.tab === "settings"
                anchors.right: parent.right
                anchors.rightMargin: 14
                anchors.verticalCenter: parent.verticalCenter
                width: 18
                height: 18
                name: "close"
                tint: Theme.muted
                MouseArea {
                    anchors.fill: parent
                    anchors.margins: -8
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.tab = "chats"
                }
            }

            Rectangle {
                visible: root.tab !== "settings"
                anchors.left: parent.left
                anchors.right: sideWait.left
                anchors.leftMargin: 56
                anchors.rightMargin: sideWait.visible ? 8 : 12
                anchors.top: parent.top
                anchors.topMargin: 11
                height: 36
                radius: 18
                color: Theme.fieldBg

                AccentGlyph {
                    anchors.left: parent.left
                    anchors.leftMargin: 12
                    anchors.verticalCenter: parent.verticalCenter
                    width: 16
                    height: 16
                    name: "search"
                    tint: Theme.hint
                }

                TextField {
                    id: sideQuery
                    anchors.fill: parent
                    anchors.leftMargin: 32
                    anchors.rightMargin: 12
                    placeholderText: "Поиск"
                    color: Theme.ink
                    placeholderTextColor: Theme.hint
                    font.family: Theme.fontFamily
                    font.pixelSize: 15
                    font.italic: false
                    verticalAlignment: TextInput.AlignVCenter
                    selectByMouse: true
                    background: Item {}
                    onTextChanged: {
                        searchPage.filterText = text
                        if (text.trim().length > 0)
                            root.tab = "search"
                        else if (root.tab === "search")
                            root.tab = "chats"
                    }
                }
            }

        }

    StackLayout {
        id: pages
        visible: !(PcBuild && root.tab === "settings")
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: PcBuild && sideFoot.visible ? sideFoot.top : parent.bottom
        anchors.top: PcBuild ? sideHead.bottom : parent.top
        // без bottomMargin — иначе под стеклянным навбаром серая «заплатка» Theme.bg
        currentIndex: (PcBuild && root.tab === "settings") ? 1
                      : root.tab === "search" ? 0
                      : root.tab === "chats" ? 1
                      : root.tab === "groups" ? 2 : 3

        SearchPage {
            id: searchPage
            opacity: pages.currentIndex === 0 ? 1 : 0
            Behavior on opacity { NumberAnimation { duration: Theme.anim(140); easing.type: Easing.OutCubic } }
            onNewChatRequested: root.newChatRequested("chat")
            onOpenChat: (peerId, title) => root.openChat(peerId, title)
        }
        ChatsPage {
            opacity: pages.currentIndex === 1 ? 1 : 0
            Behavior on opacity { NumberAnimation { duration: Theme.anim(140); easing.type: Easing.OutCubic } }
            onOpenChat: (peerId, title) => {
                if (PcBuild && root.tab === "settings")
                    root.tab = "chats"
                root.openChat(peerId, title)
            }
            onNewChatRequested: root.newChatRequested("chat")
            onBackRequested: root.backToWelcome()
        }
        GroupsPage {
            opacity: pages.currentIndex === 2 ? 1 : 0
            Behavior on opacity { NumberAnimation { duration: Theme.anim(140); easing.type: Easing.OutCubic } }
            onOpenChat: (peerId, title) => {
                if (PcBuild && root.tab === "settings")
                    root.tab = "groups"
                root.openChat(peerId, title)
            }
            onNewChatRequested: root.newChatRequested("group")
            onBackRequested: root.backToWelcome()
        }
        SettingsPage {
            id: settingsPage
            opacity: pages.currentIndex === 3 ? 1 : 0
            Behavior on opacity { NumberAnimation { duration: Theme.anim(140); easing.type: Easing.OutCubic } }
            onLogoutRequested: root.logoutRequested()
            onBackRequested: root.backToWelcome()
            onFavoritesRequested: {
                App.chat.openFavorites()
                root.openChat(-1, "Избранное")
            }
        }
    }

    Item {
        id: sideFoot
        visible: PcBuild && (root.tab === "chats" || root.tab === "groups")
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: visible ? 52 : 0

        Rectangle {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            height: 1
            color: Theme.divider
        }

        Row {
            anchors.left: parent.left
            anchors.verticalCenter: parent.verticalCenter
            anchors.leftMargin: 12
            spacing: 6
            Repeater {
                model: [
                    { key: "chats", title: "Чаты" },
                    { key: "groups", title: "Группы" }
                ]
                delegate: Rectangle {
                    required property var modelData
                    width: label.implicitWidth + 22
                    height: 30
                    radius: 15
                    color: root.tab === modelData.key ? Theme.primary : "transparent"
                    Text {
                        id: label
                        anchors.centerIn: parent
                        text: modelData.title
                        color: root.tab === modelData.key ? "#FFFFFF" : Theme.muted
                        font.family: Theme.fontFamily
                        font.pixelSize: 14
                        font.weight: Font.DemiBold
                        font.italic: false
                    }
                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            sideQuery.text = ""
                            root.tab = modelData.key
                        }
                    }
                }
            }
        }
    }

    NavBar {
        id: navBar
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: Theme.homePad - 8
        current: root.tab
        backdrop: pages
        // на «Оформление» / «Конфиденциальность» и т.п. нижняя панель скрыта
        visible: !PcBuild && !(root.tab === "settings" && !settingsPage.atRoot)
        onTabClicked: (key) => {
            if (root.tab === "settings" && key !== "settings")
                settingsPage.popToRoot()
            root.tab = key
        }
    }

    Rectangle {
        visible: PcBuild && root.tab === "settings"
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: sideHead.bottom
        anchors.bottom: parent.bottom
        z: 2
        color: Theme.dark ? "#17161C" : "#FFFFFF"
    }

    Flickable {
        visible: PcBuild && root.tab === "settings"
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: sideHead.bottom
        anchors.bottom: parent.bottom
        contentWidth: width
        contentHeight: settingsNavCol.implicitHeight + 16
        clip: true
        z: 3

        Column {
            id: settingsNavCol
            width: parent.width
            topPadding: 8
            bottomPadding: 12
            spacing: 2

            Repeater {
                model: [
                    { kind: "item", key: "profile", titleKey: "profile", icon: "profile" },
                    { kind: "item", key: "favorites", titleKey: "favorites", icon: "favorites" },
                    { kind: "label", title: "Основное" },
                    { kind: "item", key: "appearance", titleKey: "appearance", icon: "appearance" },
                    { kind: "item", key: "notifications", titleKey: "notifications", icon: "notifications" },
                    { kind: "item", key: "privacy", titleKey: "privacy", icon: "privacy" },
                    { kind: "item", key: "folders", title: "Папки", icon: "folder" },
                    { kind: "item", key: "language", titleKey: "language", icon: "language" },
                    { kind: "label", title: "Ещё" },
                    { kind: "item", key: "data", titleKey: "data", icon: "data" },
                    { kind: "item", key: "password", titleKey: "password", icon: "password" },
                    { kind: "item", key: "blacklist", titleKey: "blacklist", icon: "blacklist" },
                    { kind: "label", title: "Справка" },
                    { kind: "item", key: "tips", titleKey: "tips", icon: "tips" },
                    { kind: "item", key: "help", titleKey: "help", icon: "help" },
                    { kind: "item", key: "faq", titleKey: "faq", icon: "faq" },
                    { kind: "item", key: "logout", titleKey: "logout", icon: "logout" }
                ]
                delegate: Item {
                    required property var modelData
                    width: settingsNavCol.width
                    height: modelData.kind === "label" ? 28 : 40

                    Text {
                        visible: modelData.kind === "label"
                        anchors.left: parent.left
                        anchors.leftMargin: 16
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: 4
                        text: modelData.title || ""
                        color: Theme.muted
                        font.family: Theme.fontFamily
                        font.pixelSize: 12
                        font.weight: Font.DemiBold
                    }

                    Rectangle {
                        visible: modelData.kind === "item"
                        anchors.fill: parent
                        anchors.leftMargin: 8
                        anchors.rightMargin: 8
                        radius: 10
                        color: settingsDesk.selectedKey === modelData.key ? Theme.primarySoft : "transparent"
                    }
                    Row {
                        visible: modelData.kind === "item"
                        anchors.fill: parent
                        anchors.leftMargin: 16
                        anchors.rightMargin: 12
                        spacing: 10
                        SmoothImage {
                            anchors.verticalCenter: parent.verticalCenter
                            width: 18
                            height: 18
                            source: modelData.icon ? Theme.kit(modelData.icon, modelData.key === "logout" ? "idle" : "active") : ""
                        }
                        Text {
                            anchors.verticalCenter: parent.verticalCenter
                            width: parent.width - 28
                            text: modelData.titleKey ? I18n.t(modelData.titleKey) : (modelData.title || "")
                            color: modelData.key === "logout" ? Theme.danger : Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 14
                            font.weight: Font.DemiBold
                            elide: Text.ElideRight
                        }
                    }
                    MouseArea {
                        anchors.fill: parent
                        enabled: modelData.kind === "item"
                        cursorShape: enabled ? Qt.PointingHandCursor : Qt.ArrowCursor
                        onClicked: settingsDesk.showDesktop(modelData.key)
                    }
                }
            }
        }
    }
    }

    Rectangle {
        visible: PcBuild
        anchors.left: listPane.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: 1
        color: Theme.divider
    }

    Item {
        visible: PcBuild
        anchors.left: listPane.right
        anchors.right: peerPane.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom

        Column {
            anchors.centerIn: parent
            visible: !root.chatOpen && root.tab !== "settings"
            spacing: 14
            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 10
                Repeater {
                    model: ["#a78bfa", "#80bfff", "#ff8fab"]
                    Rectangle {
                        required property string modelData
                        required property int index
                        width: 14
                        height: 14
                        radius: 7
                        color: modelData
                        transform: Translate {
                            y: 0
                            SequentialAnimation on y {
                                running: Theme.anim(1) > 0
                                loops: Animation.Infinite
                                PauseAnimation { duration: index * 160 }
                                NumberAnimation { to: -5; duration: Theme.anim(700); easing.type: Easing.InOutCubic }
                                NumberAnimation { to: 0; duration: Theme.anim(700); easing.type: Easing.InOutCubic }
                            }
                        }
                    }
                }
            }
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "RaiseHand"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 22
                font.weight: Font.DemiBold
                font.italic: false
            }
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Выберите чат слева и поднимите руку"
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 16
                font.italic: false
            }
        }

        Loader {
            anchors.fill: parent
            active: PcBuild && root.chatOpen && root.tab !== "settings"
            sourceComponent: threadPane
        }

        Item {
            anchors.fill: parent
            visible: root.tab === "settings"

            SettingsPage {
                id: settingsDesk
                anchors.fill: parent
                anchors.leftMargin: 8
                anchors.rightMargin: 24
                onLogoutRequested: root.logoutRequested()
                onFavoritesRequested: {
                    root.tab = "chats"
                    App.chat.openFavorites()
                    root.openChat(-1, "Избранное")
                }
            }
        }
    }

    Component {
        id: threadPane
        ChatView {
            onBackRequested: App.chat.closeChat()
            onProfileRequested: {
                if (!PcBuild)
                    root.openProfile()
                else if (App.chat.activeIsGroup)
                    root.side = root.side === "group" ? "" : "group"
                else
                    root.side = root.side === "peer" ? "" : "peer"
            }
            onQuestionsRequested: {
                if (!PcBuild)
                    root.openQuestions()
                else
                    root.side = root.side === "questions" ? "" : "questions"
            }
        }
    }

    Item {
        id: peerPane
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.right: parent.right
        width: (PcBuild && root.side.length > 0 && root.chatOpen && root.tab !== "settings") ? root.sideW : 0
        visible: width > 1
        clip: true
        Behavior on width { NumberAnimation { duration: Theme.anim(280); easing.type: Easing.OutCubic } }

        Item {
            width: root.sideW
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.right: parent.right
            Rectangle {
                anchors.fill: parent
                color: Theme.dark ? "#17161C" : "#F3F1F6"
            }
            Rectangle {
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                width: 1
                color: Theme.divider
            }
            ContactProfile {
                anchors.fill: parent
                anchors.leftMargin: 1
                opacity: root.side === "peer" ? 1 : 0
                visible: opacity > 0.02
                Behavior on opacity { NumberAnimation { duration: Theme.anim(160); easing.type: Easing.OutCubic } }
                onBackRequested: root.side = ""
            }
            GroupProfile {
                anchors.fill: parent
                anchors.leftMargin: 1
                opacity: root.side === "group" ? 1 : 0
                visible: opacity > 0.02
                Behavior on opacity { NumberAnimation { duration: Theme.anim(160); easing.type: Easing.OutCubic } }
                onBackRequested: root.side = ""
                onQuestionsRequested: root.side = "questions"
            }
            QuestionsPage {
                anchors.fill: parent
                anchors.leftMargin: 1
                opacity: root.side === "questions" ? 1 : 0
                visible: opacity > 0.02
                Behavior on opacity { NumberAnimation { duration: Theme.anim(160); easing.type: Easing.OutCubic } }
                onBackRequested: root.side = App.chat.activeIsGroup ? "group" : ""
            }
        }
    }
}
