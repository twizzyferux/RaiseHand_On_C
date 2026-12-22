import QtQuick
import QtQuick.Controls
import RaiseHand

Item {
    id: root
    signal backRequested()
    signal accountDeleted()

    property string notice: ""

    readonly property var legal: [
        { t: "1. О чём этот документ", b: "Это пользовательское соглашение и политика данных RaiseHand, редакция 2026-11-24. Текст описывает, как сервис устроен сейчас. Это рабочая редакция приложения, а не заключение юриста." },
        { t: "2. Что такое RaiseHand", b: "Школьный мессенджер на этом компьютере: личные чаты, группы, фото, файлы, голосовые и вопросы. Сообщения никуда не отправляются и лежат в базе на этом устройстве. Открытой ленты нет. Сквозного шифрования нет." },
        { t: "3. Какие данные хранятся", b: "Имя, фамилия, роль, хеш пароля, ник, контакт, школа и класс, сообщения и вложения, настройки темы и приватности на устройстве. Адресную книгу телефона приложение не забирает. Пароль хранится только как хеш и в письмах не запрашивается." },
        { t: "4. Что видят другие", b: "Имя видно в чатах и поиске, пока вы сами не скрыли поля в «Конфиденциальность». Телефон, почту, строку «был(а)», аватар и участие в группах можно скрыть. Личное сообщение видит собеседник, групповое — участники группы." },
        { t: "5. Удаление", b: "Аккаунт удаляется здесь, в «Удалить аккаунт», после слова УДАЛИТЬ. Удаление приложения с компьютера базу на этом устройстве не стирает само. Исправление данных можно также попросить на help@raisehand.app, указав имя и ID. Пароль в письме присылать не нужно." },
        { t: "6. Чего сервис не обещает", b: "Нет платежей и секретного чата. Сообщение может не дойти, если человека заблокировали. RaiseHand не заменяет экстренную помощь. Поддержка не просит пароль." }
    ]

    function copy(text, message) {
        App.copyText(text)
        notice = message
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
        title: I18n.t("help")
        onBackRequested: root.backRequested()
    }

    Flickable {
        id: flick
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: header.bottom
        anchors.bottom: parent.bottom
        contentWidth: width
        contentHeight: col.implicitHeight + 28
        clip: true

        Column {
            id: col
            width: flick.width
            leftPadding: 16
            rightPadding: 16
            topPadding: 12
            spacing: 12

            Flow {
                width: col.width - 32
                spacing: 12
            Column {
                width: PcBuild ? (parent.width - 12) / 2 : parent.width
                spacing: 8
            SettingsSectionLabel { label: "Поддержка"; width: parent.width }
            SoftCard {
                width: parent.width
                height: supportCol.implicitHeight + 28
                Column {
                    id: supportCol
                    x: 16
                    y: 14
                    width: parent.width - 32
                    spacing: 10
                    Text {
                        text: "Связь с поддержкой"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(16)
                        font.weight: Font.DemiBold
                    }
                    Text {
                        width: parent.width
                        text: "Сообщение попадёт в Discord-бота поддержки. Пароль писать не нужно. Укажите ID из профиля, если вопрос про аккаунт."
                        color: Theme.muted
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(14)
                        wrapMode: Text.WordWrap
                    }
                    Rectangle {
                        width: parent.width
                        height: 88
                        radius: 14
                        color: Theme.fieldBg
                        TextInput {
                            id: supportInput
                            anchors.fill: parent
                            anchors.margins: 12
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(14)
                            wrapMode: TextInput.Wrap
                        }
                        Text {
                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.margins: 12
                            visible: supportInput.text.length === 0
                            text: "Что случилось?"
                            color: Theme.hint
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(14)
                        }
                    }
                    Rectangle {
                        width: parent.width
                        height: 46
                        radius: 14
                        color: Theme.primary
                        Text {
                            anchors.centerIn: parent
                            text: "Отправить"
                            color: "white"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(15)
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                if (App.auth.sendSupport(supportInput.text)) {
                                    supportInput.text = ""
                                    root.notice = "Сообщение ушло в поддержку"
                                } else {
                                    root.notice = App.auth.lastError
                                }
                            }
                        }
                    }
                }
            }

            }
            Column {
                width: PcBuild ? (parent.width - 12) / 2 : parent.width
                spacing: 8
            SettingsSectionLabel { label: "Частые действия"; width: parent.width }
            SoftCard {
                width: parent.width
                height: actions.implicitHeight + 8
                Column {
                    id: actions
                    width: parent.width
                    y: 4
                    Repeater {
                        model: [
                            { title: "Как узнать код класса?", key: "code" },
                            { title: "Пожаловаться на пользователя", key: "report" },
                            { title: "Политика конфиденциальности", key: "legal" },
                            { title: "Удалить аккаунт", key: "delete" }
                        ]
                        delegate: Item {
                            required property var modelData
                            required property int index
                            width: actions.width
                            height: 52
                            Rectangle {
                                visible: index > 0
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.top: parent.top
                                anchors.leftMargin: 16
                                height: 1
                                color: Theme.divider
                            }
                            Text {
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.leftMargin: 16
                                anchors.rightMargin: 36
                                anchors.verticalCenter: parent.verticalCenter
                                text: modelData.title
                                color: modelData.key === "delete" ? Theme.danger : Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(15)
                                elide: Text.ElideRight
                            }
                            SmoothImage {
                                anchors.right: parent.right
                                anchors.rightMargin: 16
                                anchors.verticalCenter: parent.verticalCenter
                                width: 16
                                height: 16
                                source: Theme.kit("back", "idle")
                                rotation: 180
                            }
                            MouseArea {
                                anchors.fill: parent
                                onClicked: {
                                    if (modelData.key === "code")
                                        root.copy("Код класса выдаёт учитель или администрация школы. Его вводят при регистрации в поле «Код класса».", "Подсказка скопирована")
                                    else if (modelData.key === "report")
                                        root.notice = App.session.loggedIn
                                            ? "Откройте профиль человека и нажмите «Пожаловаться». Он попадёт в чёрный список."
                                            : "Войдите, чтобы пожаловаться на пользователя"
                                    else if (modelData.key === "legal")
                                        legalDialog.open()
                                    else
                                        deleteDialog.open()
                                }
                            }
                        }
                    }
                }
            }
            }
            }

            Text {
                visible: root.notice.length > 0
                width: col.width - 32
                text: root.notice
                color: Theme.teacherTagText
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(13)
                wrapMode: Text.WordWrap
            }
        }
    }

    AppPopup {
        id: legalDialog
        parent: Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(root.width - 32, 420)
        height: Math.min(root.height - 80, 560)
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
                text: "Политика конфиденциальности"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(18)
                font.weight: Font.DemiBold
            }
            Flickable {
                width: parent.width
                height: parent.height - 78
                contentWidth: width
                contentHeight: legalCol.implicitHeight
                clip: true
                Column {
                    id: legalCol
                    width: parent.width
                    spacing: 12
                    Repeater {
                        model: root.legal
                        delegate: Column {
                            required property var modelData
                            width: legalCol.width
                            spacing: 4
                            Text {
                                width: parent.width
                                text: modelData.t
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(14)
                                font.weight: Font.DemiBold
                                wrapMode: Text.WordWrap
                            }
                            Text {
                                width: parent.width
                                text: modelData.b
                                color: Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(13)
                                wrapMode: Text.WordWrap
                            }
                        }
                    }
                }
            }
            Rectangle {
                width: 120
                height: 40
                radius: 14
                color: Theme.fieldBg
                anchors.horizontalCenter: parent.horizontalCenter
                Text {
                    anchors.centerIn: parent
                    text: "Закрыть"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.sp(14)
                }
                MouseArea { anchors.fill: parent; onClicked: legalDialog.close() }
            }
        }
    }

    AppPopup {
        id: deleteDialog
        parent: Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(root.width - 40, 360)
        height: deleteCol.implicitHeight + 32
        modal: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        background: Rectangle {
            radius: 18
            color: Theme.card
            border.color: Theme.stroke
            border.width: 1
        }
        onOpened: confirmField.text = ""
        Column {
            id: deleteCol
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
                font.pixelSize: Theme.sp(18)
                font.weight: Font.DemiBold
            }
            Text {
                width: parent.width
                text: "Профиль и чаты этого аккаунта будут удалены. Чтобы подтвердить, введите УДАЛИТЬ."
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(14)
                wrapMode: Text.WordWrap
            }
            TextField {
                id: confirmField
                width: parent.width
                height: 48
                placeholderText: "УДАЛИТЬ"
                color: Theme.ink
                placeholderTextColor: Theme.hint
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(16)
                leftPadding: 16
                background: Rectangle { radius: 14; color: Theme.fieldBg }
            }
            Text {
                id: deleteError
                visible: text.length > 0
                width: parent.width
                color: Theme.danger
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(13)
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
                        font.pixelSize: Theme.sp(14)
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
                        font.pixelSize: Theme.sp(14)
                        font.weight: Font.DemiBold
                    }
                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            if (confirmField.text.trim() !== "УДАЛИТЬ") {
                                deleteError.text = "Чтобы удалить аккаунт, введите УДАЛИТЬ"
                                return
                            }
                            deleteDialog.close()
                            if (App.auth.deleteAccount())
                                root.accountDeleted()
                            else
                                root.notice = App.auth.lastError || "Не удалось удалить аккаунт"
                        }
                    }
                }
            }
        }
    }
}
