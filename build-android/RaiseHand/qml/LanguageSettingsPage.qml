import QtQuick
import RaiseHand

Item {
    id: root
    signal backRequested()

    readonly property var langs: [
        { id: "ru", title: "Русский", sub: "Russian" },
        { id: "en", title: "English", sub: "English" },
        { id: "kk", title: "Қазақша", sub: "Kazakh" },
        { id: "be", title: "Беларуская", sub: "Belarusian" },
        { id: "uk", title: "Українська", sub: "Ukrainian" },
        { id: "de", title: "Deutsch", sub: "German" },
        { id: "fr", title: "Français", sub: "French" },
        { id: "es", title: "Español", sub: "Spanish" },
        { id: "zh", title: "中文", sub: "Chinese" },
        { id: "tr", title: "Türkçe", sub: "Turkish" }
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
        title: I18n.t("lang_title")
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

            Text {
                width: col.width - 32
                text: I18n.t("lang_head")
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(20)
                font.weight: Font.DemiBold
            }
            Text {
                width: col.width - 32
                text: I18n.t("lang_hint")
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(13)
                wrapMode: Text.WordWrap
            }

            SoftCard {
                width: col.width - 32
                height: list.implicitHeight + 12
                Flow {
                    id: list
                    x: 4
                    y: 4
                    width: parent.width - 8
                    spacing: 0
                    Repeater {
                        visible: false
                        model: root.langs
                        delegate: Item {
                            width: PcBuild ? Math.floor(list.width / 2) : list.width
                            height: 58
                            required property var modelData
                            readonly property bool selected: I18n.language === modelData.id

                            Rectangle {
                                anchors.fill: parent
                                anchors.leftMargin: 8
                                anchors.rightMargin: 8
                                anchors.topMargin: 3
                                anchors.bottomMargin: 3
                                radius: 16
                                color: selected ? Theme.primarySoft : "transparent"
                            }

                            Column {
                                anchors.left: parent.left
                                anchors.right: check.left
                                anchors.leftMargin: 20
                                anchors.rightMargin: 8
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: 1
                                Text {
                                    width: parent.width
                                    text: modelData.title
                                    color: selected ? Theme.primary : Theme.ink
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.sp(16)
                                    font.weight: selected ? Font.DemiBold : Font.Medium
                                    elide: Text.ElideRight
                                }
                                Text {
                                    width: parent.width
                                    text: modelData.sub
                                    color: Theme.muted
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.sp(12)
                                    elide: Text.ElideRight
                                }
                            }

                            AccentGlyph {
                                id: check
                                visible: selected
                                anchors.right: parent.right
                                anchors.rightMargin: 18
                                anchors.verticalCenter: parent.verticalCenter
                                width: 18
                                height: 18
                                name: "check"
                                tint: Theme.primary
                            }

                            MouseArea {
                                anchors.fill: parent
                                onClicked: App.prefs.language = modelData.id
                            }
                        }
                    }
                }
            }
        }
    }
}
