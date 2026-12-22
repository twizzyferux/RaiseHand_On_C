import QtQuick
import RaiseHand

Item {
    id: root
    signal backRequested()

    property string note: ""
    property string cacheLabel: ""

    function fmtBytes(n) {
        n = Number(n) || 0
        if (n < 1024) return n + " Б"
        if (n < 1024 * 1024) return (n / 1024).toFixed(1) + " КБ"
        return (n / (1024 * 1024)).toFixed(1) + " МБ"
    }
    function refreshCache() {
        cacheLabel = "Кэш медиа: " + fmtBytes(App.prefs.mediaCacheBytes())
    }
    Component.onCompleted: refreshCache()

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
        title: "Данные и память"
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

            SettingsSectionLabel { label: "Память"; width: col.width - 32 }
            SoftCard {
                width: col.width - 32
                height: storeCol.implicitHeight + 28
                Column {
                    id: storeCol
                    x: 16
                    y: 14
                    width: parent.width - 32
                    spacing: 10
                    Text {
                        width: parent.width
                        text: root.cacheLabel
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(16)
                        font.weight: Font.DemiBold
                    }
                    Text {
                        width: parent.width
                        text: "Фото из чатов, копии в галерею приложения и история поиска. Очистка не удаляет сами переписки."
                        color: Theme.muted
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(13)
                        wrapMode: Text.WordWrap
                    }
                    Rectangle {
                        width: parent.width
                        height: 44
                        radius: 14
                        color: Theme.fieldBg
                        Text {
                            anchors.centerIn: parent
                            text: "Очистить кэш"
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(15)
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                const n = App.prefs.clearMediaCache()
                                root.refreshCache()
                                root.note = "Удалено файлов: " + n
                            }
                        }
                    }
                    Rectangle {
                        width: parent.width
                        height: 44
                        radius: 14
                        color: Theme.fieldBg
                        Text {
                            anchors.centerIn: parent
                            text: "Очистить историю поиска"
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(15)
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                App.auth.clearSearchHistory()
                                root.note = "История поиска очищена"
                            }
                        }
                    }
                    Text {
                        visible: root.note.length > 0
                        width: parent.width
                        text: root.note
                        color: Theme.teacherTagText
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(13)
                        wrapMode: Text.WordWrap
                    }
                }
            }

            Flow {
                width: col.width - 32
                spacing: 12
            Column {
                width: PcBuild ? (parent.width - 12) / 2 : parent.width
                spacing: 8
            SettingsSectionLabel { label: "Загрузка медиа"; width: parent.width }
            SoftCard {
                width: parent.width
                height: mediaCol.implicitHeight + 8
                Column {
                    id: mediaCol
                    width: parent.width
                    SettingsSwitchRow {
                        title: "Автозагрузка по Wi‑Fi"
                        hint: "Фото и файлы без подтверждения"
                        prefKey: "wifi"
                    }
                    SettingsSwitchRow {
                        title: "Автозагрузка по мобильной сети"
                        hint: "Может расходовать трафик"
                        prefKey: "mobile"
                    }
                    SettingsSwitchRow {
                        title: "Кэшировать изображения"
                        hint: "Только временные превью. Фото и видео в чатах остаются"
                        prefKey: "cache"
                    }
                    SettingsSwitchRow {
                        title: "Сохранять в галерею"
                        hint: "Копировать полученные фото в галерею"
                        prefKey: "gallery"
                        showDivider: false
                    }
                }
            }

            }
            Column {
                width: PcBuild ? (parent.width - 12) / 2 : parent.width
                spacing: 8
            SettingsSectionLabel { label: "Чаты и ввод"; width: parent.width }
            SoftCard {
                width: parent.width
                height: chatCol.implicitHeight + 8
                Column {
                    id: chatCol
                    width: parent.width
                    SettingsSwitchRow {
                        title: "Свайп для ответа"
                        hint: "Жест по сообщению открывает ответ"
                        prefKey: "swipe"
                    }
                    SettingsSwitchRow {
                        title: "Двойной тап = реакция"
                        hint: "В вопросах и чатах быстрый лайк"
                        prefKey: "double_tap"
                        showDivider: false
                    }
                }
            }

            }
            Column {
                width: PcBuild ? (parent.width - 12) / 2 : parent.width
                spacing: 8
            SettingsSectionLabel { label: "Прочее"; width: parent.width }
            SoftCard {
                width: parent.width
                height: otherCol.implicitHeight + 8
                Column {
                    id: otherCol
                    width: parent.width
                    SettingsSwitchRow {
                        title: "Очищать данные при выходе"
                        hint: "Локальный кэш и история после logout"
                        prefKey: "clear_on_logout"
                    }
                    SettingsSwitchRow {
                        title: "Превью ссылок"
                        hint: "Показывать заголовок страницы по URL"
                        prefKey: "link_preview"
                        showDivider: false
                    }
                }
            }
            }
            }
        }
    }
}
