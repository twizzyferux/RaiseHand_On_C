import QtQuick
import RaiseHand

Item {
    id: root
    signal backRequested()

    property var icons: []
    property string previewPath: ""

    function iconOn(key) {
        const cur = App.prefs.appIconKey || "violet"
        if (cur === key)
            return true
        if (cur.indexOf("-") < 0)
            return key === cur + (Theme.dark ? "-dark" : "-light")
        return false
    }

    function reload() {
        icons = App.listAppIcons()
        previewPath = ""
        const n = icons ? icons.length : 0
        for (let i = 0; i < n; ++i) {
            if (root.iconOn(icons[i].key)) {
                previewPath = icons[i].path
                return
            }
        }
        if (n > 0)
            previewPath = icons[0].path
    }

    Component.onCompleted: reload()
    Connections {
        target: App.prefs
        function onChanged() { root.reload() }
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
        title: "Иконка приложения"
        onBackRequested: root.backRequested()
    }

    Flickable {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: header.bottom
        anchors.bottom: parent.bottom
        anchors.topMargin: 12
        contentWidth: width
        contentHeight: body.height + 40
        clip: true

        Column {
            id: body
            width: parent.width
            leftPadding: 16
            rightPadding: 16
            spacing: 14

            Text {
                width: parent.width - 32
                text: "Меняется только картинка значка. Кнопки и пузыри не меняются."
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(13)
                font.italic: false
                wrapMode: Text.WordWrap
            }

            SoftCard {
                width: parent.width - 32
                height: iconBody.implicitHeight + 40
                Column {
                    id: iconBody
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top: parent.top
                    anchors.topMargin: 20
                    spacing: 18
                    width: parent.width - 28

                    Column {
                        visible: previewPath.length > 0
                        width: parent.width
                        spacing: 8
                        Rectangle {
                            anchors.horizontalCenter: parent.horizontalCenter
                            width: 88
                            height: 88
                            radius: 19
                            clip: true
                            color: "transparent"
                            SmoothImage {
                                anchors.fill: parent
                                source: previewPath
                                fillMode: Image.PreserveAspectCrop
                                asynchronous: true
                            }
                        }
                        Text {
                            width: parent.width
                            horizontalAlignment: Text.AlignHCenter
                            wrapMode: Text.WordWrap
                            text: "Так значок выглядит в панели задач."
                            color: Theme.muted
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(13)
                            font.italic: false
                        }
                    }

                    Grid {
                    id: grid
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 3 * 112 + 2 * 18
                    columns: 3
                    rowSpacing: 16
                    columnSpacing: 18
                    Repeater {
                        // Сам Repeater не должен занимать первую ячейку сетки, иначе значки съезжают.
                        visible: false
                        model: root.icons
                        delegate: Column {
                            required property var modelData
                            spacing: 8
                            width: 112

                            Rectangle {
                                x: (parent.width - width) / 2
                                width: 76
                                height: 76
                                radius: 16
                                color: "transparent"
                                border.width: root.iconOn(modelData.key) ? 2.5 : 0
                                border.color: Theme.ink
                                clip: true

                                SmoothImage {
                                    anchors.fill: parent
                                    source: modelData.path
                                    fillMode: Image.PreserveAspectCrop
                                    asynchronous: true
                                }

                                MouseArea {
                                    anchors.fill: parent
                                    onClicked: App.setAppIcon(modelData.key)
                                }
                            }

                            Text {
                                width: 112
                                horizontalAlignment: Text.AlignHCenter
                                wrapMode: Text.WordWrap
                                text: modelData.label
                                color: root.iconOn(modelData.key) ? Theme.ink : Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(13)
                                font.weight: Font.DemiBold
                                font.italic: false
                            }
                        }
                    }
                }
                }
            }

            Text {
                visible: root.icons.length === 0
                width: parent.width - 32
                text: "Не найдены файлы иконок (app-icons). Проверьте assets/images/branding/app-icons."
                color: Theme.danger
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(13)
                wrapMode: Text.WordWrap
            }
        }
    }
}
