import QtQuick
import RaiseHand

Item {
    id: root
    signal backRequested()

    property int openIndex: -1

    readonly property var items: [
        { q: "Как зарегистрироваться?", a: "Укажите имя, роль (ученик или учитель), код класса и придумайте пароль. После входа можно сменить аватар и данные в «Мой профиль»." },
        { q: "Что такое код класса?", a: "Короткий ключ класса, шесть символов вроде A12-B34. Его выдаёт учитель. Без него ученик не попадает в чат своего класса." },
        { q: "Кто такие учителя в системе?", a: "Учитель регистрируется с ролью «учитель», ID начинается с буквы U. Он может отвечать на вопросы класса и видеть состав." },
        { q: "Как устроены ID ученика?", a: "Публичный ID ученика — цифры, например 1042. По нему находят в поиске, если человек не скрыл себя." },
        { q: "Работает ли RaiseHand офлайн?", a: "Полной очереди без сети в этой версии нет: отправить сообщение можно, когда приложение открыто и база на этом компьютере доступна." },
        { q: "Почему нет уведомления?", a: "Проверьте «Уведомления и звуки»: общий переключатель, личные чаты, группы, только упоминания, тихие часы и громкость." },
        { q: "Как сменить пароль?", a: "Настройки → Пароль. Введите новый пароль дважды (минимум 6 символов) и нажмите «Сохранить». Текущий пароль не спрашивается." },
        { q: "Можно ли скрыть себя из поиска?", a: "Да: Настройки → Конфиденциальность → «Скрыть себя в поиске». Там же прячутся контакт, аватар, строка «был(а)» и общие группы." },
        { q: "Что такое вопросы в группе?", a: "Участники задают вопросы, остальные ставят лайки — так видно, что важно обсудить. Ответ учителя появляется под вопросом." },
        { q: "Сколько языков поддерживается?", a: "Десять: русский, английский, казахский, белорусский, украинский, немецкий, французский, испанский, китайский и турецкий. Переводятся панель и список настроек." }
    ]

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
        title: I18n.t("faq")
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

            SettingsSectionLabel { label: "Частые вопросы"; width: col.width - 32 }

            SoftCard {
                width: col.width - 32
                height: list.implicitHeight + 12
                Flow {
                    id: list
                    x: 4
                    y: 4
                    width: parent.width - 8
                    spacing: 4
                    Repeater {
                        visible: false
                        model: root.items
                        delegate: Item {
                            required property var modelData
                            required property int index
                            readonly property bool open: root.openIndex === index
                            width: PcBuild ? Math.floor((list.width - 4) / 2) : list.width
                            height: qCol.implicitHeight + 16
                            Behavior on height {
                                NumberAnimation { duration: Theme.anim(200); easing.type: Easing.OutCubic }
                            }

                            Rectangle {
                                visible: !PcBuild && index > 0
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.top: parent.top
                                anchors.leftMargin: 16
                                height: 1
                                color: Theme.divider
                            }

                            Column {
                                id: qCol
                                x: 16
                                y: 10
                                width: parent.width - 32
                                spacing: 6
                                Row {
                                    width: parent.width
                                    spacing: 8
                                    Text {
                                        width: parent.width - 28
                                        text: modelData.q
                                        color: Theme.ink
                                        font.family: Theme.fontFamily
                                        font.pixelSize: Theme.sp(15)
                                        font.weight: Font.DemiBold
                                        wrapMode: Text.WordWrap
                                    }
                                    Text {
                                        width: 20
                                        horizontalAlignment: Text.AlignRight
                                        text: open ? "–" : "+"
                                        color: Theme.muted
                                        font.family: Theme.fontFamily
                                        font.pixelSize: Theme.sp(18)
                                    }
                                }
                                Text {
                                    visible: open
                                    width: parent.width
                                    text: modelData.a
                                    color: Theme.muted
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.sp(14)
                                    wrapMode: Text.WordWrap
                                }
                            }

                            MouseArea {
                                anchors.fill: parent
                                onClicked: root.openIndex = open ? -1 : index
                            }
                        }
                    }
                }
            }
        }
    }
}
