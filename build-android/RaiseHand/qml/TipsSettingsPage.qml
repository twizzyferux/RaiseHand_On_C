import QtQuick
import RaiseHand

Item {
    id: root
    signal backRequested()

    readonly property var tips: [
        { t: "Жест «назад»", b: "Проведите от левого края экрана — вернётесь на предыдущий экран: из чата, профиля и любого пункта настроек." },
        { t: "Вопросы и лайки", b: "В группе поднимайте вопросы — одноклассники голосуют лайками, и вопросы с большим числом лайков поднимаются наверх. Учитель может записать короткий ответ, он остаётся на этом компьютере." },
        { t: "Избранное", b: "Пункт «Избранное» в настройках открывает чат с собой: туда можно сохранять мысли и файлы." },
        { t: "Конфиденциальность", b: "Скройте телефон, аватар и поиск; ограничьте, кто может писать в личку." },
        { t: "Чёрный список", b: "Заблокированный пропадает из поиска и из списка чатов. Написать ему нельзя, пока не разблокируете." },
        { t: "Языки", b: "Названия разделов настроек и нижней панели переключаются в пункте «Язык». Внутренние экраны пока на русском." },
        { t: "Темы", b: "Тёмная тема, акцент, пузыри, размер текста и иконка приложения — в разделе «Оформление»." }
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
        title: I18n.t("tips")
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

            SettingsSectionLabel { label: "Что умеет RaiseHand"; width: col.width - 32 }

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
                        model: root.tips
                        delegate: Item {
                            required property var modelData
                            required property int index
                            width: PcBuild ? Math.floor((list.width - 4) / 2) : list.width
                            height: tipCol.implicitHeight + 22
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
                                id: tipCol
                                x: 16
                                y: 12
                                width: parent.width - 32
                                spacing: 4
                                Text {
                                    width: parent.width
                                    text: modelData.t
                                    color: Theme.ink
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.sp(16)
                                    font.weight: Font.DemiBold
                                    wrapMode: Text.WordWrap
                                }
                                Text {
                                    width: parent.width
                                    text: modelData.b
                                    color: Theme.muted
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.sp(14)
                                    wrapMode: Text.WordWrap
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
