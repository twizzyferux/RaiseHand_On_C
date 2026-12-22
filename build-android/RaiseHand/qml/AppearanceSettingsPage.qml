import QtQuick
import RaiseHand

Item {
    id: root
    signal backRequested()
    signal bubblesRequested()
    signal appIconRequested()

    readonly property var accents: ["#6A5AC8", "#E63A80", "#1F7BF0", "#EA4B3C", "#0B9858", "#E0600A"]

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
        title: I18n.t("appearance")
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

            SoftCard {
                width: col.width - 32
                height: themeCol.implicitHeight + 12
                Column {
                    id: themeCol
                    width: parent.width
                    SettingsSwitchRow {
                        title: "Тёмная тема"
                        hint: "Тёмный фон, карточки и навигация"
                        prefKey: "dark"
                        showDivider: true
                    }
                    Item {
                        width: parent.width
                        height: accentCol.implicitHeight + 16
                        Column {
                            id: accentCol
                            x: 16
                            y: 8
                            width: parent.width - 32
                            spacing: 8
                            Text {
                                text: I18n.t("appear_color")
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(15)
                                font.italic: false
                            }
                            Item {
                                width: parent.width
                                height: 64
                                LiquidGlass {
                                    anchors.fill: parent
                                    glassRadius: height / 2
                                    elevated: false
                                    chrome: true
                                }
                                Row {
                                    anchors.fill: parent
                                    Repeater {
                                        model: [
                                            { key: "search", on: false },
                                            { key: "chats", on: true },
                                            { key: "groups", on: false },
                                            { key: "settings", on: false }
                                        ]
                                        delegate: Item {
                                            required property var modelData
                                            width: parent.width / 4
                                            height: parent.height
                                            Column {
                                                anchors.centerIn: parent
                                                spacing: 2
                                                AccentGlyph {
                                                    anchors.horizontalCenter: parent.horizontalCenter
                                                    width: 22
                                                    height: 22
                                                    name: modelData.key
                                                    mask: modelData.on ? "active" : "idle"
                                                    tint: modelData.on ? Theme.primary : Theme.navIdle
                                                }
                                                Text {
                                                    anchors.horizontalCenter: parent.horizontalCenter
                                                    text: I18n.t(modelData.key)
                                                    color: modelData.on ? Theme.primary : Theme.navIdle
                                                    font.family: Theme.fontFamily
                                                    font.pixelSize: 11
                                                    font.weight: modelData.on ? Font.DemiBold : Font.Medium
                                                    font.italic: false
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            Row {
                                spacing: 12
                                Repeater {
                                    model: root.accents
                                    delegate: Rectangle {
                                        width: 32; height: 32; radius: 16
                                        color: modelData
                                        border.width: App.prefs.accentColor === modelData ? 3 : 0
                                        border.color: Theme.ink
                                        MouseArea {
                                            anchors.fill: parent
                                            onClicked: App.prefs.accentColor = modelData
                                        }
                                    }
                                }
                            }
                            Text {
                                width: parent.width
                                text: "Кнопки и вкладки. Пузыри и значок не меняются."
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

            Flow {
                width: col.width - 32
                spacing: 12
                SoftCard {
                    width: PcBuild ? (parent.width - 12) / 2 : parent.width
                    height: 64
                    SettingsNavRow {
                        anchors.fill: parent
                        title: "Пузыри сообщений"
                        hint: "Цвет ваших сообщений в чатах"
                        showDivider: false
                        onClicked: root.bubblesRequested()
                    }
                }
                SoftCard {
                    width: PcBuild ? (parent.width - 12) / 2 : parent.width
                    height: 64
                    SettingsNavRow {
                        anchors.fill: parent
                        title: "Иконка приложения"
                        hint: "Герб в панели задач и заголовке окна"
                        showDivider: false
                        onClicked: root.appIconRequested()
                    }
                }
            }

            Flow {
                width: col.width - 32
                spacing: 12
            Column {
                width: PcBuild ? (parent.width - 12) / 2 : parent.width
                spacing: 8
            SettingsSectionLabel { label: "Текст и анимация"; width: parent.width }
            SoftCard {
                width: parent.width
                height: textCol.implicitHeight + 12
                Column {
                    id: textCol
                    width: parent.width
                    Item {
                        width: parent.width
                        height: scaleCol.implicitHeight + 20
                        Column {
                            id: scaleCol
                            x: 16
                            y: 10
                            width: parent.width - 32
                            spacing: 6
                            Text {
                                text: "Размер текста  " + App.prefs.textScale.toFixed(2) + "x"
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(15)
                                font.italic: false
                            }
                            Rectangle {
                                width: parent.width
                                height: 18
                                color: "transparent"
                                Rectangle {
                                    anchors.verticalCenter: parent.verticalCenter
                                    width: parent.width
                                    height: 4
                                    radius: 2
                                    color: Theme.stroke
                                }
                                Rectangle {
                                    anchors.verticalCenter: parent.verticalCenter
                                    width: Math.max(12, parent.width * ((App.prefs.textScale - 0.85) / 0.45))
                                    height: 4
                                    radius: 2
                                    color: Theme.primary
                                }
                                Rectangle {
                                    anchors.verticalCenter: parent.verticalCenter
                                    x: Math.min(parent.width - 14, Math.max(0, parent.width * ((App.prefs.textScale - 0.85) / 0.45) - 7))
                                    width: 14; height: 14; radius: 7
                                    color: Theme.primary
                                }
                                MouseArea {
                                    anchors.fill: parent
                                    onClicked: (mouse) => {
                                        const t = Math.min(1, Math.max(0, mouse.x / width))
                                        App.prefs.textScale = Math.round((0.85 + t * 0.45) * 100) / 100
                                    }
                                    onPositionChanged: (mouse) => {
                                        if (pressed) {
                                            const t = Math.min(1, Math.max(0, mouse.x / width))
                                            App.prefs.textScale = Math.round((0.85 + t * 0.45) * 100) / 100
                                        }
                                    }
                                }
                            }
                        }
                    }
                    SettingsSwitchRow {
                        title: "Уменьшить анимации"
                        hint: "Меньше движения в переходах и кнопках"
                        prefKey: "reduce_motion"
                    }
                    SettingsChipRow {
                        title: "Герцовка (кадры в секунду)"
                        hint: "Сейчас " + App.activeFps + " Hz. На этом компьютере предел применяется со следующего запуска."
                        prefKey: "fps"
                        options: [
                            { id: "60", label: "60 Hz" },
                            { id: "120", label: "120 Hz" }
                        ]
                        showDivider: false
                        onSelected: (id) => {
                            App.prefs.fps = parseInt(id, 10)
                            App.applyPresentation()
                        }
                    }
                }
            }

            }
            Column {
                width: PcBuild ? (parent.width - 12) / 2 : parent.width
                spacing: 8
            SettingsSectionLabel { label: "Чат"; width: parent.width }
            SoftCard {
                width: parent.width
                height: chatCol.implicitHeight + 8
                Column {
                    id: chatCol
                    width: parent.width
                    SettingsChipRow {
                        title: "Углы пузырей"
                        prefKey: "bubble_corners"
                        options: [
                            { id: "sharp", label: "Острые" },
                            { id: "rounded", label: "Скруглённые" },
                            { id: "super", label: "Супер-круг" }
                        ]
                        showDivider: true
                    }
                    SettingsSwitchRow {
                        title: "Время у сообщений"
                        hint: "Показывать время отправки в ленте"
                        prefKey: "show_msg_time"
                        showDivider: false
                    }
                }
            }
            }
            }
        }
    }
}
