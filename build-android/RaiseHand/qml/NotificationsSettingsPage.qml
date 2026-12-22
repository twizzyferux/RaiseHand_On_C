import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal backRequested()

    property string quietStart: "22:00"
    property string quietEnd: "08:00"
    property bool quietOn: false
    property bool pushOn: true
    property bool soundOn: true
    property string status: ""
    readonly property real cellW: PcBuild ? Math.max(180, (width - 44) / 2) : Math.max(0, width - 32)

    function refresh() {
        quietStart = App.prefs.getString("quiet_start") || "22:00"
        quietEnd = App.prefs.getString("quiet_end") || "08:00"
        quietOn = App.prefs.getBool("quiet_hours")
        pushOn = App.prefs.getBool("notif")
        soundOn = App.prefs.getBool("sound")
    }

    function saveQuiet(start, end) {
        const ok = /^\d{1,2}:\d{2}$/.test(start) && /^\d{1,2}:\d{2}$/.test(end)
        if (!ok) {
            status = "Время в формате ЧЧ:ММ"
            return
        }
        App.prefs.setString("quiet_start", start)
        App.prefs.setString("quiet_end", end)
        status = "Интервал сохранён"
        refresh()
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
        title: I18n.t("notifications")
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

            SettingsSectionLabel { label: "Уведомления"; width: col.width - 32 }
            GridLayout {
                width: col.width - 32
                columns: PcBuild ? 2 : 1
                columnSpacing: 12
                rowSpacing: 12
            SoftCard {
                width: root.cellW
                Layout.preferredWidth: root.cellW
                Layout.minimumWidth: root.cellW
                Layout.maximumWidth: root.cellW
                Layout.alignment: Qt.AlignTop
                height: nCol.implicitHeight + 8
                Column {
                    id: nCol
                    width: parent.width
                    SettingsSwitchRow {
                        title: "Локальные уведомления"
                        hint: "Уведомления только на этом компьютере. С сервера ничего не приходит."
                        prefKey: "notif"
                    }
                    SettingsSwitchRow {
                        title: "Личные чаты"
                        hint: "Уведомления из личных переписок"
                        prefKey: "notif_dm"
                        opacity: root.pushOn ? 1 : 0.4
                    }
                    SettingsSwitchRow {
                        title: "Группы"
                        hint: "Уведомления из групповых чатов"
                        prefKey: "notif_groups"
                        opacity: root.pushOn ? 1 : 0.4
                    }
                    SettingsSwitchRow {
                        title: "Текст сообщения"
                        hint: "Показывать текст в уведомлении"
                        prefKey: "notif_preview"
                        opacity: root.pushOn ? 1 : 0.4
                    }
                    SettingsSwitchRow {
                        title: "Вопросы в группах"
                        hint: "Новые вопросы в группах"
                        prefKey: "notif_questions"
                        opacity: root.pushOn ? 1 : 0.4
                    }
                    SettingsSwitchRow {
                        title: "Только упоминания в группах"
                        hint: "Игнорировать обычные групповые, кроме @вас"
                        prefKey: "notif_mentions_only"
                        showDivider: false
                        opacity: root.pushOn ? 1 : 0.4
                    }
                }
            }

            SoftCard {
                width: root.cellW
                Layout.preferredWidth: root.cellW
                Layout.minimumWidth: root.cellW
                Layout.maximumWidth: root.cellW
                Layout.alignment: Qt.AlignTop
                height: quietCol.implicitHeight + 12
                Column {
                    id: quietCol
                    width: parent.width
                    SettingsSwitchRow {
                        title: "Тихие часы"
                        hint: "Не беспокоить в указанный интервал"
                        prefKey: "quiet_hours"
                        showDivider: false
                    }
                    Item {
                        width: parent.width
                        height: timeRow.implicitHeight
                        Row {
                        id: timeRow
                        x: 16
                        width: parent.width - 32
                        spacing: 12
                        enabled: root.quietOn
                        opacity: root.quietOn ? 1 : 0.4
                        Column {
                            spacing: 4
                            width: (parent.width - 12) / 2
                            Text { text: "Начало"; color: Theme.muted; font.family: Theme.fontFamily; font.pixelSize: Theme.sp(12); font.italic: false }
                            TextField {
                                width: parent.width
                                text: root.quietStart
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(15)
                                horizontalAlignment: TextInput.AlignHCenter
                                inputMethodHints: Qt.ImhDigitsOnly
                                background: Rectangle { radius: 12; color: Theme.fieldBg }
                                onEditingFinished: root.saveQuiet(text, root.quietEnd)
                            }
                        }
                        Column {
                            spacing: 4
                            width: (parent.width - 12) / 2
                            Text { text: "Конец"; color: Theme.muted; font.family: Theme.fontFamily; font.pixelSize: Theme.sp(12); font.italic: false }
                            TextField {
                                width: parent.width
                                text: root.quietEnd
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(15)
                                horizontalAlignment: TextInput.AlignHCenter
                                inputMethodHints: Qt.ImhDigitsOnly
                                background: Rectangle { radius: 12; color: Theme.fieldBg }
                                onEditingFinished: root.saveQuiet(root.quietStart, text)
                            }
                        }
                    }
                    }
                    Item {
                        width: parent.width
                        height: quietHint.implicitHeight
                    Text {
                        id: quietHint
                        x: 16
                        width: parent.width - 32
                        topPadding: 8
                        bottomPadding: 8
                        text: root.quietOn && App.prefs.inQuietHours()
                              ? "Сейчас тихие часы: входящие звуки заглушены"
                              : "Уведомления снова приходят после конца интервала. Ночной интервал (22:00–08:00) тоже считается."
                        color: Theme.muted
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(12)
                        font.italic: false
                        wrapMode: Text.WordWrap
                    }
                    }
                }
            }
            }

            SettingsSectionLabel { label: "Звуки"; width: col.width - 32 }
            SoftCard {
                width: col.width - 32
                height: sCol.implicitHeight + 8
                Column {
                    id: sCol
                    width: parent.width
                    SettingsSwitchRow {
                        title: "Звуки"
                        hint: "Общий переключатель звуков в приложении"
                        prefKey: "sound"
                    }
                    SettingsSwitchRow {
                        title: "Входящие"
                        hint: "Звук при новом сообщении"
                        prefKey: "sound_in"
                        opacity: root.soundOn ? 1 : 0.4
                    }
                    SettingsSwitchRow {
                        title: "Исходящие"
                        hint: "Короткий звук при отправке сообщения"
                        prefKey: "sound_out"
                        showDivider: false
                        opacity: root.soundOn ? 1 : 0.4
                    }
                    SettingsChipRow {
                        title: "Громкость"
                        prefKey: "volume"
                        options: [
                            { id: "quiet", label: "Тихо" },
                            { id: "normal", label: "Нормально" },
                            { id: "loud", label: "Громко" }
                        ]
                        showDivider: true
                    }
                    SettingsChipRow {
                        title: "Звук уведомления"
                        prefKey: "notif_sound"
                        options: [
                            { id: "default", label: "Обычный" },
                            { id: "soft", label: "Мягкий" },
                            { id: "none", label: "Без звука" }
                        ]
                        showDivider: false
                    }
                    Item {
                        width: parent.width
                        height: 44
                    Rectangle {
                        x: 16
                        width: parent.width - 32
                        height: 44
                        radius: 14
                        color: Theme.fieldBg
                        Row {
                            anchors.centerIn: parent
                            spacing: 8
                            Text {
                                anchors.verticalCenter: parent.verticalCenter
                                text: "▶"
                                color: Theme.primary
                                font.pixelSize: Theme.sp(14)
                            }
                            Text {
                                anchors.verticalCenter: parent.verticalCenter
                                text: "Прослушать звук входящего"
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(14)
                                font.italic: false
                            }
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: root.status = App.previewIncomingSound()
                        }
                    }
                    }
                    Text {
                        visible: root.status.length > 0
                        x: 16
                        width: sCol.width - 32
                        text: root.status
                        color: Theme.muted
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(12)
                        wrapMode: Text.WordWrap
                    }
                    Item { height: 10; width: 1 }
                }
            }
        }
    }
}
