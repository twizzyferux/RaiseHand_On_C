import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal backRequested()
    signal accountDeleted()

    property bool termsAccepted: false
    property string contactLine: ""
    property string statusLine: ""
    readonly property real cellW: PcBuild ? Math.max(180, (width - 44) / 2) : Math.max(0, width - 32)

    function refresh() {
        const card = App.auth.accountCard()
        termsAccepted = !!card.termsAccepted
        const hidden = App.prefs.getBool("hide_contact")
        contactLine = hidden ? "Контакт скрыт от других" : (card.contactValue || "Контакт не указан")
        const who = App.prefs.getString("who_can_write") || "all"
        const whoText = who === "nobody" ? "никто" : (who === "contacts" ? "только контакты" : "все")
        statusLine = "Сейчас: поиск " + (App.prefs.getBool("hide_search") ? "скрыт" : "открыт")
            + ", писать могут " + whoText
            + ", прочтения " + (App.prefs.getBool("read_receipts") ? "отправляются" : "выключены")
            + ", «печатает» " + (App.prefs.getBool("typing") ? "включено" : "скрыто")
            + ". " + contactLine + "."
    }

    Component.onCompleted: refresh()
    Connections {
        target: App.prefs
        function onChanged() { root.refresh() }
    }

    Rectangle { anchors.fill: parent; color: PcBuild ? "transparent" : Theme.bg }

    PageHeader {
        id: header
        showBack: !PcBuild
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.leftMargin: Theme.pagePadding
        anchors.rightMargin: Theme.pagePadding
        anchors.topMargin: Theme.safeTop
        title: I18n.t("privacy")
        onBackRequested: root.backRequested()
    }

    Flickable {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: header.bottom
        anchors.bottom: parent.bottom
        anchors.topMargin: 8
        contentWidth: width
        contentHeight: col.height + 28
        clip: true

        Column {
            id: col
            width: parent.width
            leftPadding: 16
            rightPadding: 16
            spacing: 12

            GridLayout {
                width: col.width - 32
                columns: PcBuild ? 2 : 1
                columnSpacing: 12
                rowSpacing: 12
            Column {
                width: root.cellW
                Layout.preferredWidth: root.cellW
                Layout.minimumWidth: root.cellW
                Layout.maximumWidth: root.cellW
                Layout.alignment: Qt.AlignTop
                spacing: 8
            SettingsSectionLabel { label: "Профиль"; width: parent.width }
            SoftCard {
                width: parent.width
                height: profileCol.implicitHeight + 8
                Column {
                    id: profileCol
                    width: parent.width
                    SettingsSwitchRow {
                        title: I18n.t("priv_contact")
                        hint: "Другие не увидят ваш контакт в профиле"
                        prefKey: "hide_contact"
                        mirrorPrivacy: true
                    }
                    SettingsSwitchRow {
                        title: I18n.t("priv_seen")
                        hint: "Под именем в чате не пишется «был(а) недавно»."
                        prefKey: "hide_last_seen"
                        mirrorPrivacy: true
                    }
                    SettingsSwitchRow {
                        title: I18n.t("priv_avatar")
                        hint: "Вместо фото — нейтральная заглушка"
                        prefKey: "hide_avatar"
                        mirrorPrivacy: true
                    }
                    SettingsSwitchRow {
                        title: I18n.t("priv_groups")
                        hint: "Не показывать, в каких группах вы вместе"
                        prefKey: "hide_groups"
                        mirrorPrivacy: true
                        showDivider: false
                    }
                }
            }

            }
            Column {
                width: root.cellW
                Layout.preferredWidth: root.cellW
                Layout.minimumWidth: root.cellW
                Layout.maximumWidth: root.cellW
                Layout.alignment: Qt.AlignTop
                spacing: 8
            SettingsSectionLabel { label: "Поиск"; width: parent.width }
            SoftCard {
                width: parent.width
                height: searchCol.implicitHeight + 8
                Column {
                    id: searchCol
                    width: parent.width
                    SettingsSwitchRow {
                        title: I18n.t("priv_search")
                        hint: "Вас нельзя найти по имени, нику или ID"
                        prefKey: "hide_search"
                        mirrorPrivacy: true
                        showDivider: false
                    }
                }
            }

            }
            Column {
                width: root.cellW
                Layout.preferredWidth: root.cellW
                Layout.minimumWidth: root.cellW
                Layout.maximumWidth: root.cellW
                Layout.alignment: Qt.AlignTop
                spacing: 8
            SettingsSectionLabel { label: "Сообщения"; width: parent.width }
            SoftCard {
                width: parent.width
                height: msgCol.implicitHeight + 8
                Column {
                    id: msgCol
                    width: parent.width
                    SettingsChipRow {
                        title: I18n.t("priv_who")
                        hint: "«Никто» и «Контакты» действуют на этом компьютере. Избранное и группы остаются."
                        prefKey: "who_can_write"
                        options: [
                            { id: "all", label: "Все" },
                            { id: "contacts", label: "Контакты" },
                            { id: "nobody", label: "Никто" }
                        ]
                        showDivider: false
                        onSelected: (id) => {
                            if (App.session.loggedIn)
                                App.prefs.setPrivacyFor(App.session.publicId, "who_can_write", id)
                        }
                    }
                }
            }

            }
            Column {
                width: root.cellW
                Layout.preferredWidth: root.cellW
                Layout.minimumWidth: root.cellW
                Layout.maximumWidth: root.cellW
                Layout.alignment: Qt.AlignTop
                spacing: 8
            SettingsSectionLabel { label: "Активность"; width: parent.width }
            SoftCard {
                width: parent.width
                height: actCol.implicitHeight + 8
                Column {
                    id: actCol
                    width: parent.width
                    SettingsSwitchRow {
                        title: I18n.t("priv_read")
                        hint: "Пока выключено, чужие сообщения не отмечаются прочитанными"
                        prefKey: "read_receipts"
                        mirrorPrivacy: true
                    }
                    SettingsSwitchRow {
                        title: I18n.t("priv_typing")
                        hint: "Другие увидят, когда вы набираете текст"
                        prefKey: "typing"
                        mirrorPrivacy: true
                        showDivider: false
                    }
                }
            }

            }
            }
            SettingsSectionLabel { label: "Аккаунт"; width: col.width - 32 }
            SoftCard {
                width: col.width - 32
                height: accCol.implicitHeight + 16
                Column {
                    id: accCol
                    width: parent.width
                    leftPadding: 16
                    rightPadding: 16
                    topPadding: 12
                    bottomPadding: 8
                    spacing: 10

                    Text {
                        width: parent.width - parent.leftPadding - parent.rightPadding
                        text: root.statusLine
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(13)
                        font.italic: false
                        wrapMode: Text.WordWrap
                    }

                    Text {
                        width: parent.width - parent.leftPadding - parent.rightPadding
                        text: root.termsAccepted
                              ? "Правила приняты · версия 2026-11-24"
                              : "Правила ещё не приняты"
                        color: Theme.muted
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(12)
                        font.italic: false
                        wrapMode: Text.WordWrap
                    }

                    Rectangle {
                        width: parent.width - parent.leftPadding - parent.rightPadding
                        height: 44
                        radius: 14
                        color: Theme.fieldBg
                        Text {
                            anchors.centerIn: parent
                            text: "Открыть правила"
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(15)
                            font.italic: false
                        }
                        MouseArea { anchors.fill: parent; onClicked: rulesDialog.open() }
                    }

                    Rectangle {
                        visible: !root.termsAccepted
                        width: parent.width - parent.leftPadding - parent.rightPadding
                        height: 44
                        radius: 14
                        color: Theme.primary
                        Text {
                            anchors.centerIn: parent
                            text: "Записать согласие"
                            color: Theme.primaryText
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(15)
                            font.weight: Font.DemiBold
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                if (App.auth.acceptTerms())
                                    root.refresh()
                            }
                        }
                    }

                    SettingsChipRow {
                        title: "Удалять аккаунт, если не заходить"
                        hint: "От 3 месяцев до 2 лет. Если не открывать приложение дольше, аккаунт удалится при следующем запуске."
                        prefKey: "inactivity"
                        options: [
                            { id: "3m", label: "3 месяца" },
                            { id: "6m", label: "6 месяцев" },
                            { id: "1y", label: "1 год" },
                            { id: "18m", label: "1,5 года" },
                            { id: "2y", label: "2 года" }
                        ]
                        onSelected: (id) => {
                            var m = 12
                            if (id === "3m") m = 3
                            else if (id === "6m") m = 6
                            else if (id === "1y") m = 12
                            else if (id === "18m") m = 18
                            else if (id === "2y") m = 24
                            App.auth.setInactiveDeleteMonths(m)
                        }
                    }

                    Rectangle {
                        width: parent.width - parent.leftPadding - parent.rightPadding
                        height: 48
                        radius: 16
                        color: Theme.danger
                        Text {
                            anchors.centerIn: parent
                            text: "Удалить аккаунт"
                            color: "white"
                            font.family: Theme.fontFamily
                            font.pixelSize: 16
                            font.weight: Font.DemiBold
                            font.italic: false
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: deleteDialog.open()
                        }
                    }
                }
            }
        }
    }

    AppPopup {
        id: deleteDialog
        anchors.centerIn: parent
        width: Math.min(parent.width - 48, 340)
        height: delCol.implicitHeight + 28
        modal: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        background: Rectangle {
            radius: 18
            color: Theme.card
            border.color: Theme.stroke
            border.width: 1
        }
        Column {
            id: delCol
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 16
            spacing: 12
            Text {
                width: parent.width
                text: "Удалить аккаунт?"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 18
                font.weight: Font.DemiBold
                font.italic: false
            }
            Text {
                width: parent.width
                text: "Все данные профиля и чаты этого аккаунта будут удалены без возможности восстановления."
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 14
                font.italic: false
                wrapMode: Text.WordWrap
            }
            Row {
                spacing: 10
                anchors.horizontalCenter: parent.horizontalCenter
                Rectangle {
                    width: 120; height: 40; radius: 14
                    color: Theme.fieldBg
                    Text {
                        anchors.centerIn: parent
                        text: "Отмена"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: 14
                        font.italic: false
                    }
                    MouseArea { anchors.fill: parent; onClicked: deleteDialog.close() }
                }
                Rectangle {
                    width: 120; height: 40; radius: 14
                    color: Theme.danger
                    Text {
                        anchors.centerIn: parent
                        text: "Удалить"
                        color: "white"
                        font.family: Theme.fontFamily
                        font.pixelSize: 14
                        font.weight: Font.DemiBold
                        font.italic: false
                    }
                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            deleteDialog.close()
                            if (App.auth.deleteAccount())
                                root.accountDeleted()
                        }
                    }
                }
            }
        }
    }

    AppPopup {
        id: rulesDialog
        anchors.centerIn: parent
        width: Math.min(parent.width - 40, 360)
        height: Math.min(parent.height - 80, 420)
        modal: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        background: Rectangle {
            radius: 18
            color: Theme.card
            border.color: Theme.stroke
            border.width: 1
        }
        Column {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 10
            Text {
                text: "Правила RaiseHand"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(18)
                font.weight: Font.DemiBold
            }
            Flickable {
                width: parent.width
                height: parent.height - 90
                contentHeight: rulesText.implicitHeight
                clip: true
                Text {
                    id: rulesText
                    width: parent.width
                    text: "Версия 2026-11-24.\n\n"
                          + "1. Не передавайте пароль и код входа другим людям.\n"
                          + "2. В чатах нельзя оскорблять, угрожать и рассылать спам.\n"
                          + "3. Контакт, аватар, статус и общие группы можно скрыть в этом разделе.\n"
                          + "4. Кто может писать вам, задаётся отдельно: все, только контакты или никто.\n"
                          + "5. Прочтения и индикатор «печатает…» можно выключить.\n"
                          + "6. Если не заходить дольше выбранного срока, аккаунт удаляется при следующем входе.\n"
                          + "7. Удаление аккаунта стирает профиль без восстановления."
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.sp(14)
                    wrapMode: Text.WordWrap
                }
            }
            Rectangle {
                width: parent.width
                height: 40
                radius: 14
                color: Theme.primary
                Text {
                    anchors.centerIn: parent
                    text: "Закрыть"
                    color: Theme.primaryText
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.sp(14)
                    font.weight: Font.DemiBold
                }
                MouseArea { anchors.fill: parent; onClicked: rulesDialog.close() }
            }
        }
    }
}
