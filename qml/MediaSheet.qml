import QtQuick
import QtQuick.Layouts
import RaiseHand

Item {
    id: sheet
    property bool shown: false
    property bool dragging: false
    property real shift: 1
    property string tab: "photo"
    onTabChanged: {
        mediaBar.sync(false)
        indicator.glide()
    }

    property var picked: []
    signal photoChosen(string url)
    signal sendFile(string url)
    signal albumReady(var urls, string caption)

    function orderOf(url) {
        return picked.indexOf(url) + 1
    }

    function togglePick(url) {
        const list = picked.slice()
        const at = list.indexOf(url)
        if (at >= 0)
            list.splice(at, 1)
        else if (list.length < 10)
            list.push(url)
        picked = list
    }

    function commitPick() {
        if (!picked.length)
            return
        const urls = picked.slice()
        const cap = albumCaption.text
        albumReady(urls, cap)
        picked = []
        albumCaption.text = ""
        close()
    }

    readonly property var cells: {
        const photos = App.gallery.photos
        const videos = App.gallery.videos
        const docs = App.gallery.files
        if (tab === "video")
            return videos
        if (tab === "file")
            return docs
        const list = ["__camera__"]
        for (let i = 0; i < photos.length; ++i)
            list.push(photos[i])
        return list
    }

    function open() {
        tab = "photo"
        shown = true
        shift = 0
        App.gallery.refresh()
        if (App.call.state === "idle")
            App.gallery.startCamera()
    }

    function close() {
        shown = false
        shift = 1
        picked = []
        albumCaption.text = ""
        App.gallery.stopCamera()
    }

    function fileTitle(url) {
        const s = String(url || "")
        const i = Math.max(s.lastIndexOf("/"), s.lastIndexOf("\\"))
        const name = i >= 0 ? s.slice(i + 1) : s
        return decodeURIComponent(name)
    }

    visible: shown || shift < 0.98
    Behavior on shift {
        enabled: !dragging
        NumberAnimation { duration: Theme.anim(280); easing.type: Easing.OutCubic }
    }

    Rectangle {
        anchors.fill: parent
        color: "#66000000"
        opacity: 1 - sheet.shift
        MouseArea {
            anchors.fill: parent
            onClicked: sheet.close()
        }
    }

    Rectangle {
        id: panel
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.bottomMargin: -sheet.shift * height
        height: Math.round(parent.height * 0.72)
        radius: 22
        color: Theme.bg

        states: State {
            name: "pc"
            when: PcBuild
            AnchorChanges {
                target: panel
                anchors.left: undefined
                anchors.right: undefined
                anchors.bottom: undefined
                anchors.horizontalCenter: panel.parent.horizontalCenter
                anchors.verticalCenter: panel.parent.verticalCenter
            }
            PropertyChanges {
                target: panel
                width: Math.min(560, Math.max(360, panel.parent.width - 80))
                height: Math.min(640, Math.max(420, panel.parent.height - 96))
                radius: 28
                opacity: 1 - sheet.shift
                anchors.bottomMargin: 0
            }
        }

        Item {
            id: pickBar
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: mediaBar.top
            anchors.bottomMargin: sheet.picked.length > 0 ? 8 : 0
            height: sheet.picked.length > 0 ? 112 : 0
            visible: height > 0
            z: 4
            clip: true

            Rectangle {
                anchors.fill: parent
                color: Theme.bg
            }

            Flickable {
                id: pickedFlick
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.leftMargin: 12
                anchors.rightMargin: 12
                anchors.topMargin: 8
                height: 48
                contentWidth: pickedRow.width
                contentHeight: 48
                clip: true
                Row {
                    id: pickedRow
                    spacing: 6
                    Repeater {
                        model: sheet.picked
                        delegate: Item {
                            required property var modelData
                            width: 48
                            height: 48
                            readonly property bool movie: {
                                const s = String(modelData).toLowerCase()
                                return s.endsWith(".mp4") || s.endsWith(".mov") || s.endsWith(".webm")
                            }
                            Image {
                                anchors.fill: parent
                                visible: !parent.movie
                                fillMode: Image.PreserveAspectCrop
                                source: modelData
                            }
                            Rectangle {
                                anchors.fill: parent
                                visible: parent.movie
                                color: "#1A1922"
                                Text {
                                    anchors.centerIn: parent
                                    text: "▶"
                                    color: "white"
                                    font.pixelSize: 14
                                }
                            }
                            Rectangle {
                                anchors.fill: parent
                                color: "transparent"
                                border.width: 1
                                border.color: "#CCFFFFFF"
                                radius: 8
                            }
                            MouseArea {
                                anchors.fill: parent
                                onClicked: sheet.togglePick(modelData)
                            }
                        }
                    }
                }
            }

            Rectangle {
                anchors.left: parent.left
                anchors.right: sendPick.left
                anchors.leftMargin: 12
                anchors.rightMargin: 8
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 8
                height: 40
                radius: 14
                color: Theme.fieldBg
                TextInput {
                    id: albumCaption
                    anchors.fill: parent
                    anchors.leftMargin: 12
                    anchors.rightMargin: 12
                    verticalAlignment: TextInput.AlignVCenter
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    clip: true
                }
                Text {
                    anchors.left: parent.left
                    anchors.leftMargin: 12
                    anchors.verticalCenter: parent.verticalCenter
                    visible: albumCaption.text.length === 0
                    text: "Подпись"
                    color: Theme.hint
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                }
            }

            Rectangle {
                id: sendPick
                anchors.right: parent.right
                anchors.rightMargin: 12
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 8
                width: sendPickLabel.implicitWidth + 28
                height: 40
                radius: 20
                color: Theme.primary
                Text {
                    id: sendPickLabel
                    anchors.centerIn: parent
                    text: "Отправить " + sheet.picked.length
                    color: "white"
                    font.family: Theme.fontFamily
                    font.pixelSize: 15
                    font.weight: Font.DemiBold
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: sheet.commitPick()
                }
            }
        }

        Item {
            visible: !PcBuild
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            height: 28
            z: 6
            Rectangle {
                width: 36
                height: 4
                radius: 2
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: parent.top
                anchors.topMargin: 8
                color: Theme.hint
            }
            DragHandler {
                id: sheetDrag
                target: null
                xAxis.enabled: false
                onActiveChanged: {
                    if (active) {
                        sheet.dragging = true
                        return
                    }
                    const shouldClose = sheet.shift > 0.22
                    sheet.dragging = false
                    if (shouldClose)
                        sheet.close()
                    else
                        sheet.shift = 0
                }
                onTranslationChanged: {
                    const h = Math.max(1, panel.height)
                    sheet.shift = Math.max(0, Math.min(1, sheetDrag.translation.y / h))
                }
            }
        }

        Flickable {
            id: galleryFlick
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.topMargin: PcBuild ? 8 : 28
            contentWidth: width
            contentHeight: grid.height + mediaBar.height + pickBar.height + Theme.homePad + 20
            clip: true

            Grid {
                id: grid
                width: parent.width - 4
                x: 2
                columns: sheet.tab === "file" ? 1 : 3
                spacing: 2

                Repeater {
                    model: sheet.cells
                    delegate: Item {
                        id: cell
                        required property int index
                        required property var modelData
                        readonly property bool camera: modelData === "__camera__"
                        property real press: 0
                        width: sheet.tab === "file" ? grid.width : (grid.width - 4) / 3
                        height: sheet.tab === "file" ? 56 : width
                        transform: Scale {
                            origin.x: cell.width / 2
                            origin.y: cell.height / 2
                            xScale: 1 - cell.press * 0.03
                            yScale: 1 - cell.press * 0.03
                        }
                        Behavior on press {
                            NumberAnimation { duration: Theme.anim(180); easing.type: Easing.OutCubic }
                        }

                        Rectangle {
                            anchors.fill: parent
                            color: camera ? "#1A1922" : Theme.card
                        }

                        GalleryPreview {
                            anchors.fill: parent
                            visible: camera
                            gallery: App.gallery
                        }

                        Image {
                            anchors.fill: parent
                            visible: !camera && sheet.tab !== "file"
                            source: camera ? "" : modelData
                            fillMode: Image.PreserveAspectCrop
                            asynchronous: true
                        }

                        Rectangle {
                            anchors.fill: parent
                            visible: !camera && sheet.tab !== "file" && sheet.orderOf(modelData) > 0
                            color: "#55000000"
                        }

                        Rectangle {
                            visible: !camera && sheet.tab !== "file"
                            anchors.right: parent.right
                            anchors.top: parent.top
                            anchors.margins: 6
                            width: 22
                            height: 22
                            radius: 11
                            color: sheet.orderOf(modelData) > 0 ? Theme.primary : "transparent"
                            border.width: 1.5
                            border.color: "white"
                            Text {
                                anchors.centerIn: parent
                                visible: sheet.orderOf(modelData) > 0
                                text: sheet.orderOf(modelData)
                                color: "white"
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                                font.bold: true
                            }
                        }

                        Text {
                            anchors.fill: parent
                            anchors.margins: 12
                            visible: sheet.tab === "file"
                            text: sheet.fileTitle(modelData)
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                            verticalAlignment: Text.AlignVCenter
                            elide: Text.ElideMiddle
                        }

                        SmoothImage {
                            anchors.centerIn: parent
                            visible: camera && !App.gallery.cameraReady
                            width: 28
                            height: 28
                            source: Theme.kit("video", "onaccent")
                        }

                        MouseArea {
                            anchors.fill: parent
                            onPressed: cell.press = 1
                            onReleased: cell.press = 0
                            onCanceled: cell.press = 0
                            onClicked: {
                                if (camera) {
                                    App.gallery.snap()
                                    return
                                }
                                if (sheet.tab === "file") {
                                    sheet.sendFile(modelData)
                                    sheet.close()
                                    return
                                }
                                sheet.togglePick(modelData)
                            }
                        }
                    }
                }
            }

            Text {
                anchors.centerIn: parent
                visible: sheet.tab !== "photo" && sheet.cells.length === 0
                text: sheet.tab === "video" ? "Нет видео" : "Нет файлов"
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 15
            }
        }

        Item {
            id: mediaBar
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: Theme.homePad
            width: Math.min(parent.width - 24, 360)
            height: 64
            z: 6

            function sync(snap) {
                for (var i = 0; i < tabRow.count; i++) {
                    var item = tabRow.itemAt(i)
                    if (!item || item.key !== sheet.tab)
                        continue
                    indicator.anchorHome = tabs.x + item.x + item.width / 2
                    if (snap && !indicator.moving)
                        indicator.anchor = indicator.anchorHome
                    return
                }
            }

            LiquidGlass {
                anchors.fill: parent
                glassRadius: height / 2
                elevated: false
                chrome: true
                blurAmount: 0.92
                backdrop: galleryFlick
            }

            Item {
                id: stage
                anchors.fill: parent
                z: 2
                clip: true

                Item {
                    id: indicator
                    property real anchorHome: 0
                    property real anchor: 0
                    property bool moving: anchorAnim.running
                    readonly property real pad: 6
                    readonly property real restW: 104
                    readonly property real restH: 50
                    width: restW
                    height: restH
                    x: Math.max(pad, Math.min(stage.width - width - pad, anchor - width / 2))
                    y: (stage.height - height) / 2
                    z: 3

                    function glide() {
                        anchorAnim.stop()
                        anchorAnim.from = anchor
                        anchorAnim.to = anchorHome
                        anchorAnim.start()
                    }

                    NumberAnimation {
                        id: anchorAnim
                        target: indicator
                        property: "anchor"
                        duration: Theme.anim(220)
                        easing.type: Easing.OutCubic
                    }

                    Rectangle {
                        anchors.fill: parent
                        radius: height / 2
                        color: Theme.dark ? Qt.rgba(Theme.primary.r, Theme.primary.g, Theme.primary.b, 0.92)
                                          : Theme.card
                        antialiasing: true
                    }
                }

                Row {
                    id: tabs
                    anchors.centerIn: parent
                    spacing: 2
                    z: 4
                    onXChanged: mediaBar.sync(true)
                    onWidthChanged: mediaBar.sync(true)

                    Repeater {
                        id: tabRow
                        model: [
                            { key: "photo", title: "Фото" },
                            { key: "video", title: "Видео" },
                            { key: "file", title: "Файлы" }
                        ]
                        delegate: Item {
                            required property var modelData
                            readonly property string key: modelData.key
                            readonly property bool active: key === sheet.tab
                            width: 112
                            height: 52

                            Text {
                                anchors.centerIn: parent
                                text: modelData.title
                                color: active ? (Theme.dark ? Theme.primaryText : Theme.primary) : Theme.navIdle
                                font.family: Theme.fontFamily
                                font.pixelSize: 16
                                font.weight: active ? Font.DemiBold : Font.Medium
                            }

                            MouseArea {
                                anchors.fill: parent
                                onClicked: sheet.tab = key
                            }
                        }
                    }
                }
            }

            onWidthChanged: sync(true)
            Component.onCompleted: Qt.callLater(function() { sync(true) })
        }
    }
}
