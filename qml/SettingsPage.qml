import QtQuick
import QtQuick.Controls
import RaiseHand

Item {
    id: root
    signal logoutRequested()
    signal backRequested()
    signal favoritesRequested()

    readonly property real hubPad: 16
    readonly property real rowH: 60
    readonly property real iconSz: 36

    readonly property real groupRadius: 28
    // хаб настроек — навбар виден; на подэкранах (оформление и т.п.) — нет
    readonly property bool atRoot: settingsStack.depth <= 1
    property string selectedKey: "profile"
    property int deskTaps: 0

    function popToRoot() {
        while (settingsStack.depth > 1)
            settingsStack.pop()
    }

    function popOne() {
        if (settingsStack.depth > 1)
            settingsStack.pop()
    }

    function popSettings() {
        Qt.callLater(function() {
            if (settingsStack.depth > 1)
                settingsStack.pop()
        })
    }

    AppStack {
        id: settingsStack
        anchors.fill: parent
        slide: !PcBuild
        initialItem: PcBuild ? profilePage : mainSettings
    }

    EdgeBack {
        stack: settingsStack
        enabled: false
    }

    component SettingsRow: Item {
        id: rowRoot
        property string title: ""
        property string icon: ""
        property string key: ""
        property bool danger: false
        signal activated()

        width: parent ? parent.width : 320
        height: root.rowH

        Rectangle {
            anchors.fill: parent
            radius: 16
            color: rowRoot.danger ? Qt.rgba(Theme.danger.r, Theme.danger.g, Theme.danger.b, 0.08) : (Theme.dark ? "#18FFFFFF" : "#12000000")
            visible: rowPress.containsMouse
            opacity: rowPress.pressed ? 1 : 0.55
        }

        Row {
            z: 1
            anchors.fill: parent
            anchors.leftMargin: 14
            anchors.rightMargin: 14
            spacing: 14

            Item {
                width: root.iconSz
                height: root.iconSz
                anchors.verticalCenter: parent.verticalCenter
                Rectangle {
                    anchors.fill: parent
                    radius: 11
                    color: rowRoot.danger ? Theme.danger : Theme.primary
                }
                SmoothImage {
                    anchors.centerIn: parent
                    width: parent.width * 0.56
                    height: parent.height * 0.56
                    source: Theme.kit(rowRoot.icon, "onaccent")
                    fillMode: Image.PreserveAspectFit
                    asynchronous: true
                }
            }

            Text {
                anchors.verticalCenter: parent.verticalCenter
                width: parent.width - root.iconSz - 14
                text: rowRoot.title
                color: rowRoot.danger ? Theme.danger : Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 16
                font.weight: rowRoot.danger ? Font.DemiBold : Font.Medium
                font.italic: false
                elide: Text.ElideRight
            }
        }

        MouseArea {
            id: rowPress
            anchors.fill: parent
            hoverEnabled: true
            onClicked: rowRoot.activated()
        }
    }

    component SettingsGroup: SoftCard {
        id: groupRoot
        default property alias content: bodyCol.data
        // явная ширина задаётся снаружи; высота — по строкам
        height: bodyCol.implicitHeight + 8
        cardRadius: root.groupRadius
        elevated: true
        border.width: 0

        Column {
            id: bodyCol
            width: parent.width
            y: 4
        }
    }

    Component {
        id: mainSettings
        Item {
            Rectangle { anchors.fill: parent; color: PcBuild ? "transparent" : Theme.bg }

            Item {
                id: settingsHead
                visible: !PcBuild
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                height: visible ? Theme.safeTop + 78 : 0
                Text {
                    id: settingsTitle
                    anchors.left: parent.left
                    anchors.bottom: parent.bottom
                    anchors.leftMargin: 16
                    anchors.bottomMargin: 6
                    anchors.right: settingsWait.left
                    anchors.rightMargin: 12
                    text: I18n.t("settings")
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 34
                    font.bold: true
                    elide: Text.ElideRight
                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            root.deskTaps += 1
                            deskReset.restart()
                            if (root.deskTaps >= 10) {
                                root.deskTaps = 0
                                root.openSetting("logs")
                            }
                        }
                    }
                }
                Timer {
                    id: deskReset
                    interval: 4000
                    onTriggered: root.deskTaps = 0
                }
                NetWait {
                    id: settingsWait
                    anchors.right: parent.right
                    anchors.rightMargin: 16
                    anchors.verticalCenter: settingsTitle.verticalCenter
                }
            }

            Flickable {
                id: flick
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                anchors.top: settingsHead.bottom
                contentWidth: width
                contentHeight: hub.implicitHeight + 100
                clip: true
                boundsBehavior: Flickable.StopAtBounds

                Column {
                    id: hub
                    width: flick.width
                    spacing: 12
                    leftPadding: root.hubPad
                    rightPadding: root.hubPad
                    topPadding: PcBuild ? Theme.safeTop + 8 : 8
                    bottomPadding: 150
                    readonly property real innerW: width - leftPadding - rightPadding

                    // Профиль — как в Flet: без карточки, только аватар + мета
                    Item {
                        width: hub.innerW
                        height: profileRow.implicitHeight + 26

                        Row {
                            id: profileRow
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.top: parent.top
                            anchors.topMargin: 8
                            spacing: 14

                            AvatarCircle {
                                seed: App.session.userId
                                label: App.session.displayName
                                imageSource: App.auth.myAvatarUrl
                                size: 72
                            }

                            Column {
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: 2
                                width: parent.width - 86

                                Row {
                                    spacing: 6
                                    width: parent.width
                                    Text {
                                        width: Math.min(implicitWidth, parent.width - 24)
                                        text: App.session.displayName
                                        color: Theme.ink
                                        font.family: Theme.fontFamily
                                        font.pixelSize: 20
                                        font.weight: Font.Bold
                                        font.italic: false
                                        elide: Text.ElideRight
                                    }
                                    SmoothImage {
                                        anchors.verticalCenter: parent.verticalCenter
                                        width: 14
                                        height: 14
                                        source: Theme.kit("back", "idle")
                                        rotation: 180
                                    }
                                }
                                Text {
                                    visible: App.session.nickname.length > 0
                                    text: "@" + App.session.nickname
                                    color: Theme.muted
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 14
                                    font.italic: false
                                }
                                Text {
                                    text: "ID: " + App.session.publicId
                                    color: Theme.muted
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 14
                                    font.italic: false
                                }
                            }
                        }

                        MouseArea {
                            anchors.fill: profileRow
                            onClicked: root.openSetting("profile")
                        }
                    }

                    // Группа 1
                    SettingsGroup {
                        width: hub.innerW
                        SettingsRow {
                            title: I18n.t("profile"); icon: "profile"; key: "profile"
                            onActivated: root.openSetting("profile")
                        }
                        SettingsRow {
                            title: I18n.t("favorites"); icon: "favorites"; key: "favorites"
                            onActivated: root.openSetting("favorites")
                        }
                    }

                    SettingsSectionLabel {
                        label: "ОСНОВНОЕ"
                        width: hub.innerW
                        leftPadding: 12
                        topPadding: 10
                    }
                    SettingsGroup {
                        width: hub.innerW
                        SettingsRow {
                            title: I18n.t("appearance"); icon: "appearance"
                            onActivated: root.openSetting("appearance")
                        }
                        SettingsRow {
                            title: I18n.t("notifications"); icon: "notifications"
                            onActivated: root.openSetting("notifications")
                        }
                        SettingsRow {
                            title: I18n.t("privacy"); icon: "privacy"
                            onActivated: root.openSetting("privacy")
                        }
                        SettingsRow {
                            title: "Папки"; icon: "folder"
                            onActivated: root.openSetting("folders")
                        }
                        SettingsRow {
                            title: I18n.t("language"); icon: "language"
                            onActivated: root.openSetting("language")
                        }
                    }

                    SettingsSectionLabel {
                        label: "ЕЩЁ"
                        width: hub.innerW
                        leftPadding: 12
                        topPadding: 10
                    }
                    SettingsGroup {
                        width: hub.innerW
                        SettingsRow {
                            title: I18n.t("data"); icon: "data"
                            onActivated: root.openSetting("data")
                        }
                        SettingsRow {
                            title: I18n.t("password"); icon: "password"
                            onActivated: root.openSetting("password")
                        }
                        SettingsRow {
                            title: I18n.t("blacklist"); icon: "blacklist"
                            onActivated: root.openSetting("blacklist")
                        }
                    }

                    SettingsSectionLabel {
                        label: "СПРАВКА"
                        width: hub.innerW
                        leftPadding: 12
                        topPadding: 10
                    }
                    SettingsGroup {
                        width: hub.innerW
                        SettingsRow {
                            title: I18n.t("tips"); icon: "tips"
                            onActivated: root.openSetting("tips")
                        }
                        SettingsRow {
                            title: I18n.t("help"); icon: "help"
                            onActivated: root.openSetting("help")
                        }
                        SettingsRow {
                            title: I18n.t("faq"); icon: "faq"
                            onActivated: root.openSetting("faq")
                        }
                        SettingsRow {
                            title: I18n.t("logout"); icon: "logout"; danger: true
                            onActivated: root.openSetting("logout")
                        }
                    }
                }
            }
        }
    }

    Component { id: dataMemoryPage; DataMemoryPage { onBackRequested: root.popSettings() } }
    Component {
        id: profilePage
        ProfileSettingsPage {
            onBackRequested: root.popSettings()
            onPrivacyRequested: settingsStack.push(privacyPage)
            onAvatarRequested: settingsStack.push(avatarPage)
        }
    }
    Component { id: avatarPage; AvatarSettingsPage { onBackRequested: root.popSettings() } }
    Component { id: passwordPage; PasswordSettingsPage { onBackRequested: root.popSettings() } }
    Component { id: notificationsPage; NotificationsSettingsPage { onBackRequested: root.popSettings() } }
    Component {
        id: appearancePage
        AppearanceSettingsPage {
            onBackRequested: root.popSettings()
            onBubblesRequested: settingsStack.push(bubblesPage)
            onAppIconRequested: settingsStack.push(appIconPage)
        }
    }
    Component { id: bubblesPage; BubblesSettingsPage { onBackRequested: root.popSettings() } }
    Component { id: appIconPage; AppIconSettingsPage { onBackRequested: root.popSettings() } }
    Component {
        id: privacyPage
        PrivacySettingsPage {
            onBackRequested: root.popSettings()
            onAccountDeleted: root.logoutRequested()
        }
    }
    Component { id: blacklistPage; BlacklistSettingsPage { onBackRequested: root.popSettings() } }
    Component { id: languagePage; LanguageSettingsPage { onBackRequested: root.popSettings() } }
    Component { id: tipsPage; TipsSettingsPage { onBackRequested: root.popSettings() } }
    Component {
        id: helpPage
        HelpSettingsPage {
            onBackRequested: root.popSettings()
            onAccountDeleted: root.logoutRequested()
        }
    }
    Component { id: faqPage; FaqSettingsPage { onBackRequested: root.popSettings() } }
    Component { id: foldersPage; FoldersSettingsPage { onBackRequested: root.popSettings() } }
    Component { id: logsPage; LogsSettingsPage { onBackRequested: root.popSettings() } }

    function showDesktop(key) {
        selectedKey = key
        if (key === "favorites" || key === "logout") {
            openSetting(key)
            return
        }
        while (settingsStack.depth > 1)
            settingsStack.pop(StackView.Immediate)
        const page = desktopPage(key)
        if (page)
            settingsStack.replace(page)
    }

    function desktopPage(key) {
        if (key === "data") return dataMemoryPage
        if (key === "profile") return profilePage
        if (key === "password") return passwordPage
        if (key === "notifications") return notificationsPage
        if (key === "appearance") return appearancePage
        if (key === "privacy") return privacyPage
        if (key === "blacklist") return blacklistPage
        if (key === "language") return languagePage
        if (key === "tips") return tipsPage
        if (key === "help") return helpPage
        if (key === "faq") return faqPage
        if (key === "folders") return foldersPage
        if (key === "logs") return logsPage
        return null
    }

    function openSetting(key) {
        if (key === "data") settingsStack.push(dataMemoryPage)
        else if (key === "profile") settingsStack.push(profilePage)
        else if (key === "password") settingsStack.push(passwordPage)
        else if (key === "notifications") settingsStack.push(notificationsPage)
        else if (key === "appearance") settingsStack.push(appearancePage)
        else if (key === "privacy") settingsStack.push(privacyPage)
        else if (key === "blacklist") settingsStack.push(blacklistPage)
        else if (key === "language") settingsStack.push(languagePage)
        else if (key === "tips") settingsStack.push(tipsPage)
        else if (key === "help") settingsStack.push(helpPage)
        else if (key === "faq") settingsStack.push(faqPage)
        else if (key === "folders") settingsStack.push(foldersPage)
        else if (key === "logs") settingsStack.push(logsPage)
        else if (key === "favorites") {
            App.chat.openFavorites()
            root.favoritesRequested()
        } else if (key === "logout") {
            root.logoutRequested()
        }
    }
}
