import QtQuick
import RaiseHand

Item {
    id: root
    signal backRequested()

    property string notice: ""

    readonly property var swatches: [
        { id: "#6A5AC8", label: "Фиолетовый" },
        { id: "#E63A80", label: "Розовый" },
        { id: "#1F7BF0", label: "Голубой" },
        { id: "#EA4B3C", label: "Коралл" },
        { id: "#0B9858", label: "Зелёный" },
        { id: "#E0600A", label: "Оранжевый" }
    ]

    function pickColor(hex, label) {
        App.prefs.bubbleColor = hex
        notice = "Исходящие: " + label
    }

    Rectangle { anchors.fill: parent; color: PcBuild ? "transparent" : Theme.bg }

    PageHeader {
        id: header
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.leftMargin: Theme.pagePadding
        anchors.rightMargin: Theme.pagePadding
        anchors.topMargin: Theme.safeTop
        title: "Пузыри сообщений"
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
            SettingsSectionLabel { label: "Цвет исходящих"; width: parent.width }
            SoftCard {
                width: parent.width
                height: colors.implicitHeight + 28
                Column {
                    id: colors
                    x: 16
                    y: 14
                    width: parent.width - 32
                    spacing: 12
                    Item {
                        width: parent.width
                        height: inBubble.height + outBubble.height + 10
                        Rectangle {
                            id: inBubble
                            width: Math.min(parent.width * 0.78, inTxt.implicitWidth + 28)
                            height: inTxt.implicitHeight + 16
                            radius: Theme.radiusBubble
                            color: Theme.bubbleIn
                            Text {
                                id: inTxt
                                anchors.centerIn: parent
                                text: "А это входящее"
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(15)
                            }
                        }
                        Rectangle {
                            id: outBubble
                            anchors.right: parent.right
                            anchors.bottom: parent.bottom
                            width: outTxt.width + 24
                            height: outTxt.implicitHeight + 16
                            radius: Theme.radiusBubble
                            color: Theme.bubbleOut
                            Text {
                                id: outTxt
                                anchors.centerIn: parent
                                width: Math.min(260, colors.width - 48)
                                text: "Привет! Это пример вашего сообщения"
                                color: "white"
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(15)
                                wrapMode: Text.Wrap
                            }
                        }
                    }
                    Text {
                        width: parent.width
                        text: "Только исходящие"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(16)
                        font.weight: Font.DemiBold
                        horizontalAlignment: Text.AlignHCenter
                    }
                    Row {
                        anchors.horizontalCenter: parent.horizontalCenter
                        spacing: 12
                        Repeater {
                            model: root.swatches
                            delegate: Rectangle {
                                required property var modelData
                                width: 40
                                height: 40
                                radius: 20
                                color: modelData.id
                                border.width: String(App.prefs.bubbleColor).toUpperCase() === modelData.id ? 3 : 0
                                border.color: Theme.bg
                                MouseArea {
                                    anchors.fill: parent
                                    onClicked: root.pickColor(modelData.id, modelData.label)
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
            SettingsSectionLabel { label: "Форма"; width: parent.width }
            SoftCard {
                width: parent.width
                height: corners.implicitHeight + 8
                Column {
                    id: corners
                    width: parent.width
                    SettingsChipRow {
                        title: "Углы пузырей"
                        hint: "Те же углы, что в чате"
                        prefKey: "bubble_corners"
                        options: [
                            { id: "sharp", label: "Острые" },
                            { id: "rounded", label: "Скруглённые" },
                            { id: "super", label: "Супер-круг" }
                        ]
                        showDivider: false
                        onSelected: (id) => {
                            const name = id === "sharp" ? "острые" : (id === "super" ? "супер-круг" : "скруглённые")
                            root.notice = "Углы: " + name
                        }
                    }
                }
            }
            }
            }

            Text {
                width: col.width - 32
                text: root.notice.length > 0
                      ? root.notice + ". В чате исходящие перекрасятся сразу."
                      : "Цвет и углы применяются к исходящим сообщениям в чате сразу. Акцент кнопок отсюда не меняется."
                color: root.notice.length > 0 ? Theme.teacherTagText : Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(13)
                wrapMode: Text.WordWrap
            }
        }
    }
}
