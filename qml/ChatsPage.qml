import QtQuick
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal openChat(int peerId, string title)
    signal newChatRequested()
    signal backRequested()

    property string folder: "all"
    property int unreadAll: 0
    property int freshCount: 0
    property int shownCurrent: 0
    property int prefsTick: 0
    property int page: 0
    property var folderList: []
    property var chips: []

    function reloadFolders() {
        var raw = App.prefs.getString("chat_folders") || "[]"
        var parsed = []
        try {
            parsed = JSON.parse(raw)
        } catch (e) {
            parsed = []
        }
        folderList = Array.isArray(parsed) ? parsed : []
    }

    function folderCount() {
        return 2 + folderList.length
    }

    property string folderKey: ""

    function askFolder(key, item, mx, my) {
        folderKey = String(key)
        folderPop.reload()
        const p = item.mapToItem(root, mx, my)
        folderPop.x = Math.max(8, Math.min(p.x, width - folderPop.width - 8))
        folderPop.y = Math.max(8, Math.min(p.y, height - 200))
        folderPop.open()
    }

    function goPage(next) {
        next = Math.max(0, Math.min(folderCount() - 1, next))
        page = next
        if (next <= 0)
            folder = "all"
        else if (next === 1)
            folder = "unread"
        else
            folder = (folderList[next - 2] && folderList[next - 2].id) ? folderList[next - 2].id : "all"
        recount()
    }

    Component.onCompleted: {
        App.chat.refreshChats()
        recount()
    }

    Connections {
        target: App.chats
        function onCountChanged() { root.recount() }
    }
    Connections {
        target: App.prefs
        function onChanged() {
            root.prefsTick++
            root.reloadFolders()
            root.recount()
        }
    }

    function shortTime(s) {
        s = s || ""
        if (s.indexOf(" ") >= 0)
            return s.split(" ")[1].slice(0, 5)
        if (s.length > 10)
            return s.slice(11, 16)
        return s.length ? s : ""
    }

    function rowShown(which, favorites, unread, peerId) {
        if (which === "unread" || which === "fresh")
            return unread > 0
        if (which === "personal")
            return !favorites
        if (!which || which === "all")
            return true
        for (var i = 0; i < folderList.length; ++i) {
            if (folderList[i].id !== which)
                continue
            return root.folderHas(folderList[i], root.memberKey(peerId))
        }
        return true
    }

    function memberKey(peer) {
        return String(peer)
    }

    function folderHas(entry, key) {
        var peers = (entry && entry.peers) ? entry.peers : []
        for (var j = 0; j < peers.length; ++j) {
            if (memberKey(peers[j]) === key)
                return true
        }
        return false
    }

    function unreadInFolder(entry) {
        var sum = 0
        var n = App.chats.count
        for (var i = 0; i < n; ++i) {
            var r = App.chats.get(i)
            if (!r)
                continue
            if (folderHas(entry, memberKey(r.peerId)))
                sum += r.unread || 0
        }
        return sum
    }

    property var folderGroups: []

    function groupsInFolder(which) {
        return []
    }

    function stepFolder(dir) {
        goPage(page + dir)
    }

    function recount() {
        reloadFolders()
        var all = 0
        var fresh = 0
        var shown = 0
        var n = App.chats.count
        for (var i = 0; i < n; ++i) {
            var r = App.chats.get(i)
            if (!r || r.peerId === undefined)
                continue
            var u = r.unread || 0
            all += u
            if (u > 0)
                fresh += 1
            if (rowShown(folder, !!r.favorites, u, r.peerId))
                shown += 1
        }
        folderGroups = groupsInFolder(folder)
        shown += folderGroups.length
        unreadAll = all
        freshCount = fresh
        shownCurrent = shown
        var list = [
            { key: "all", title: "Все чаты", count: all },
            { key: "unread", title: "Непрочитанные", count: fresh }
        ]
        for (var f = 0; f < folderList.length; ++f) {
            list.push({
                key: folderList[f].id,
                title: folderList[f].title || "Папка",
                count: unreadInFolder(folderList[f])
            })
        }
        chips = list
        if (page > list.length - 1)
            page = 0
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Item {
            Layout.fillWidth: true
            visible: !PcBuild
            Layout.preferredHeight: PcBuild ? 0 : Theme.safeTop + 78

            Text {
                id: chatsTitle
                anchors.left: parent.left
                anchors.bottom: parent.bottom
                anchors.leftMargin: 16
                anchors.bottomMargin: 6
                anchors.right: netWait.left
                anchors.rightMargin: 12
                text: I18n.t("chats")
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 34
                font.bold: true
                font.italic: false
                elide: Text.ElideRight
            }
            NetWait {
                id: netWait
                anchors.right: parent.right
                anchors.rightMargin: 16
                anchors.verticalCenter: chatsTitle.verticalCenter
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: 60

            Flickable {
                id: chipFlick
                anchors.fill: parent
                anchors.leftMargin: 12
                anchors.rightMargin: 12
                contentWidth: chipRow.implicitWidth
                contentHeight: height
                flickableDirection: Flickable.HorizontalFlick
                boundsBehavior: Flickable.StopAtBounds
                clip: true

            Row {
                id: chipRow
                width: implicitWidth
                anchors.verticalCenter: parent.verticalCenter
                spacing: 10

                Repeater {
                    model: root.chips
                    delegate: Rectangle {
                        required property var modelData
                        required property int index
                        readonly property bool on: root.page === index
                        readonly property bool hasCount: modelData.count > 0
                        width: chipInner.implicitWidth + 32
                        height: 42
                        radius: 21
                        color: on ? Theme.primary : Theme.card
                        border.width: on ? 0 : 1
                        border.color: Theme.dark ? "#33FFFFFF" : "#D9D3C8"

                        Row {
                            id: chipInner
                            anchors.centerIn: parent
                            spacing: 8
                            Text {
                                id: chipTitle
                                text: modelData.title
                                color: on ? "#FFFFFF" : Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: 15
                                font.weight: Font.DemiBold
                                font.italic: false
                                elide: Text.ElideRight
                                width: Math.min(implicitWidth, 180)
                            }
                            Rectangle {
                                id: chipBadge
                                visible: hasCount
                                width: visible ? Math.max(20, chipCount.implicitWidth + 12) : 0
                                height: 20
                                radius: 10
                                color: on ? "#33FFFFFF" : Theme.badge
                                Text {
                                    id: chipCount
                                    anchors.centerIn: parent
                                    text: modelData.count > 999 ? "999+" : String(modelData.count)
                                    color: "#FFFFFF"
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 12
                                    font.weight: Font.DemiBold
                                    font.italic: false
                                }
                            }
                        }
                        TapHandler {
                            onTapped: root.goPage(index)
                        }
                        onOnChanged: {
                            if (!on)
                                return
                            const target = Math.max(0, x - 24)
                            chipFlick.contentX = Math.min(target, Math.max(0, chipFlick.contentWidth - chipFlick.width))
                        }
                    }
                }
            }
            }
        }

        Item {
            id: deck
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            Item {
                width: deck.width
                height: deck.height
                x: 0

                Repeater {
                    model: [root.folder]
                    delegate: Item {
                        required property int index
                        required property string modelData
                        x: index * deck.width
                        width: deck.width
                        height: deck.height

        AppList {
            id: chatList
            property string viewFolder: modelData
            width: parent.width
            height: parent.height
            model: App.chats
            header: Column {
                width: chatList.width
                visible: root.folderGroups.length > 0
                height: visible ? implicitHeight : 0
                Repeater {
                    model: root.folderGroups
                    delegate: Item {
                        required property var modelData
                        width: chatList.width
                        height: PcBuild ? 66 : 86
                        Rectangle {
                            anchors.fill: parent
                            anchors.leftMargin: PcBuild ? 6 : 10
                            anchors.rightMargin: PcBuild ? 6 : 10
                            anchors.topMargin: PcBuild ? 1 : 4
                            anchors.bottomMargin: PcBuild ? 1 : 4
                            radius: PcBuild ? 12 : 20
                            color: Theme.card
                        }
                        Text {
                            anchors.left: parent.left
                            anchors.leftMargin: PcBuild ? 22 : 28
                            anchors.verticalCenter: parent.verticalCenter
                            width: parent.width - 80
                            text: modelData.title
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 17
                            font.weight: Font.DemiBold
                            elide: Text.ElideRight
                        }
                        MouseArea {
                            anchors.fill: parent
                            acceptedButtons: Qt.LeftButton | Qt.RightButton
                            onClicked: (mouse) => {
                                if (mouse.button === Qt.RightButton) {
                                    root.askFolder("g:" + modelData.groupId, parent, mouse.x, mouse.y)
                                    return
                                }
                                const gid = modelData.groupId
                                const title = modelData.title
                                Qt.callLater(() => {
                                    App.chat.openGroup(gid, title)
                                    root.openChat(gid, title)
                                })
                            }
                        }
                    }
                }
            }
            spacing: 0
            footer: Item {
                width: deck.width
                height: PcBuild ? 12 : Theme.homePad + 168
            }

            delegate: Item {
                id: row
                width: deck.width
                required property int index
                required property int peerId
                required property string title
                required property string lastMessage
                required property string lastAt
                required property int unread
                required property bool pinned
                required property bool favorites
                required property string tag
                required property string avatarUrl
                required property int seed
                required property bool lastMine
                required property bool lastRead
                readonly property bool shown: root.rowShown(ListView.view.viewFolder, favorites, unread, peerId)
                readonly property bool muted: {
                    root.prefsTick
                    return !favorites && App.prefs.isMuted(App.session.publicId, peerId)
                }
                height: shown ? (PcBuild ? 66 : 86) : 0
                visible: shown
                clip: true
                property real press: 0
                property real arrive: (Theme.anim(1) === 0 || index >= 8) ? 1 : 0
                opacity: 0.15 + 0.85 * arrive
                transform: Scale {
                    origin.x: row.width / 2
                    origin.y: row.height / 2
                    xScale: 1 - row.press * 0.012
                    yScale: 1 - row.press * 0.012
                }
                Timer {
                    interval: Math.min(index, 8) * Math.max(16, Theme.anim(32))
                    running: row.arrive < 1
                    onTriggered: arriveAnim.start()
                }
                NumberAnimation {
                    id: arriveAnim
                    target: row
                    property: "arrive"
                    to: 1
                    duration: Theme.anim(260)
                    easing.type: Easing.OutCubic
                }
                Behavior on press {
                    NumberAnimation { duration: Theme.anim(220); easing.type: Easing.OutCubic }
                }

                Rectangle {
                    visible: row.shown
                    anchors.fill: parent
                    anchors.leftMargin: PcBuild ? 6 : 10
                    anchors.rightMargin: PcBuild ? 6 : 10
                    anchors.topMargin: PcBuild ? 1 : 4
                    anchors.bottomMargin: PcBuild ? 1 : 4
                    radius: PcBuild ? 12 : 20
                    color: (PcBuild && ((row.favorites && App.chat.activeIsFavorites)
                            || (!row.favorites && !App.chat.activeIsGroup
                                && row.peerId === App.chat.activePeerId && App.chat.activePeerId !== 0)))
                           ? Theme.primarySoft : Theme.card
                }

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: PcBuild ? 14 : 22
                    anchors.rightMargin: PcBuild ? 14 : 22
                    spacing: 12

                    Item {
                        Layout.preferredWidth: PcBuild ? 46 : Theme.avatarSize
                        Layout.preferredHeight: PcBuild ? 46 : Theme.avatarSize
                        Layout.alignment: Qt.AlignVCenter
                        AvatarCircle {
                            anchors.fill: parent
                            visible: !row.favorites
                            seed: row.seed
                            label: row.title
                            imageSource: row.avatarUrl || ""
                            size: PcBuild ? 46 : Theme.avatarSize
                        }
                        FavoritesAvatar {
                            visible: row.favorites
                            anchors.fill: parent
                            size: PcBuild ? 46 : Theme.avatarSize
                        }
                    }

                    ColumnLayout {
                        Layout.fillWidth: true
                        Layout.alignment: Qt.AlignVCenter
                        spacing: 3

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 6
                            Text {
                                Layout.fillWidth: true
                                text: row.title
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: 17
                                font.weight: Font.DemiBold
                                font.italic: false
                                elide: Text.ElideRight
                            }
                            Rectangle {
                                visible: row.tag.length > 0
                                Layout.preferredWidth: tagLab.implicitWidth + 10
                                Layout.preferredHeight: 18
                                radius: 6
                                color: Theme.teacherTag
                                Text {
                                    id: tagLab
                                    anchors.centerIn: parent
                                    text: row.tag
                                    color: Theme.teacherTagText
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 11
                                    font.bold: true
                                    font.italic: false
                                }
                            }
                            AccentGlyph {
                                visible: row.pinned
                                Layout.preferredWidth: 14
                                Layout.preferredHeight: 14
                                name: "pin"
                                tint: Theme.primary
                            }
                            Text {
                                text: root.shortTime(row.lastAt)
                                color: Theme.hint
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                                font.italic: false
                            }
                        }

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 8
                            Text {
                                Layout.fillWidth: true
                                text: row.lastMessage.length ? row.lastMessage : "Нет сообщений"
                                color: Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: 15
                                font.italic: false
                                elide: Text.ElideRight
                            }
                            ReceiptTicks {
                                visible: row.unread <= 0 && row.lastMine && !row.favorites
                                Layout.alignment: Qt.AlignVCenter
                                read: row.lastRead
                                onOutgoing: false
                                waiting: App.chat.pendingTick >= 0 && App.chat.messageWaiting(row.lastId, false)
                            }
                            Rectangle {
                                visible: row.unread > 0
                                Layout.preferredWidth: Math.max(22, unreadLab.implicitWidth + 10)
                                Layout.preferredHeight: 22
                                Layout.alignment: Qt.AlignVCenter
                                radius: 11
                                color: row.muted ? Theme.hint : Theme.badge
                                Text {
                                    id: unreadLab
                                    anchors.centerIn: parent
                                    text: row.unread > 99 ? "99+" : String(row.unread)
                                    color: "white"
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 12
                                    font.bold: true
                                    font.italic: false
                                }
                            }
                            AccentGlyph {
                                visible: row.muted && row.unread <= 0
                                Layout.preferredWidth: 16
                                Layout.preferredHeight: 16
                                name: "mute"
                                tint: Theme.primary
                            }
                        }
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    enabled: row.shown
                    acceptedButtons: Qt.LeftButton | Qt.RightButton
                    onPressed: row.press = 1
                    onReleased: row.press = 0
                    onCanceled: row.press = 0
                    onClicked: (mouse) => {
                        if (mouse.button === Qt.RightButton && !row.favorites) {
                            root.askFolder(String(row.peerId), row, mouse.x, mouse.y)
                            return
                        }
                        const isFav = row.favorites
                        const pid = row.peerId
                        const title = row.title
                        Qt.callLater(() => {
                            if (isFav)
                                App.chat.openFavorites()
                            else
                                App.chat.openChat(pid, title)
                            root.openChat(pid, title)
                        })
                    }
                    onPressAndHold: {
                        if (row.favorites || row.peerId <= 0)
                            return
                        rowMenu.peerId = row.peerId
                        const p = row.mapToItem(root, width / 2, height / 2)
                        rowMenu.x = Math.max(8, Math.min(p.x, root.width - rowMenu.width - 8))
                        rowMenu.y = Math.max(8, Math.min(p.y, root.height - rowMenu.height - 8))
                        rowMenu.open()
                    }
                }
            }
        }

                        Text {
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.verticalCenterOffset: 20
                            visible: root.shownCurrent === 0
                            text: (modelData === "unread" || modelData === "fresh")
                                  ? I18n.t("empty_unread")
                                  : (modelData === "all" ? I18n.t("empty_chats")
                                     : "В этой папке пока нет чатов")
                            color: Theme.muted
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                            font.italic: false
                        }
                    }
                }
            }
        }
    }

    AppPopup {
        id: rowMenu
        z: 39
        padding: 6
        modal: true
        dim: false
        width: 200
        height: rowMenuCol.implicitHeight + 12
        property int peerId: 0
        background: Rectangle {
            radius: 16
            color: Theme.card
            border.width: 1
            border.color: Theme.dark ? "#24FFFFFF" : "#4AD5D0C8"
        }
        Column {
            id: rowMenuCol
            width: 188
            spacing: 2
            Item {
                width: parent.width
                height: 44
                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 12
                    text: "Закрепить"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        App.chat.togglePin(rowMenu.peerId)
                        rowMenu.close()
                    }
                }
            }
            Item {
                width: parent.width
                height: 44
                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 12
                    text: "В папку"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        const p = rowMenu.mapToItem(root, 12, rowMenu.height)
                        rowMenu.close()
                        root.askFolder(String(rowMenu.peerId), root, p.x, p.y)
                    }
                }
            }
        }
    }

    AppPopup {
        id: folderPop
        z: 40
        padding: 8
        modal: true
        dim: false
        width: 240
        height: Math.min(320, folderPopCol.implicitHeight + 16)
        property var folders: []
        function reload() {
            var raw = App.prefs.getString("chat_folders") || "[]"
            var parsed = []
            try { parsed = JSON.parse(raw) } catch (e) { parsed = [] }
            folders = Array.isArray(parsed) ? parsed : []
        }
        function contains(folder) {
            var peers = (folder && folder.peers) ? folder.peers : []
            for (var i = 0; i < peers.length; ++i) {
                if (String(peers[i]) === root.folderKey)
                    return true
            }
            return false
        }
        function toggle(folder) {
            var next = []
            for (var i = 0; i < folders.length; ++i) {
                var item = folders[i]
                if (item.id !== folder.id) {
                    next.push(item)
                    continue
                }
                var peers = (item.peers || []).slice()
                var at = -1
                for (var j = 0; j < peers.length; ++j) {
                    if (String(peers[j]) === root.folderKey)
                        at = j
                }
                if (at >= 0)
                    peers.splice(at, 1)
                else
                    peers.push(root.folderKey)
                next.push({ id: item.id, title: item.title, peers: peers, rules: item.rules || [] })
            }
            App.prefs.setString("chat_folders", JSON.stringify(next))
            reload()
        }
        background: Rectangle {
            radius: 16
            color: Theme.card
            border.width: 1
            border.color: Theme.dark ? "#24FFFFFF" : "#4AD5D0C8"
        }
        Column {
            id: folderPopCol
            width: 224
            spacing: 2
            Text {
                width: parent.width
                leftPadding: 8
                topPadding: 4
                bottomPadding: 6
                wrapMode: Text.Wrap
                text: folderPop.folders.length ? "В какие папки входит" : "Сначала создайте папку в настройках"
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 13
            }
            Repeater {
                model: folderPop.folders
                delegate: Item {
                    required property var modelData
                    width: folderPopCol.width
                    height: 40
                    AccentGlyph {
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.left: parent.left
                        anchors.leftMargin: 8
                        width: 16
                        height: 16
                        name: "check"
                        visible: folderPop.contains(modelData)
                        tint: Theme.primary
                    }
                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.left: parent.left
                        anchors.leftMargin: 30
                        text: modelData.title
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: 15
                        elide: Text.ElideRight
                        width: parent.width - 40
                    }
                    MouseArea {
                        anchors.fill: parent
                        onClicked: folderPop.toggle(modelData)
                    }
                }
            }
        }
    }

    KitIconButton {
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.rightMargin: 16
        anchors.bottomMargin: Theme.homePad + 88
        visible: !PcBuild
        width: 56
        height: 56
        z: 4
        iconName: "plus"
        filled: true
        iconSize: 24
        backdrop: deck
        onClicked: root.newChatRequested()
    }

    DragHandler {
        target: null
        yAxis.enabled: false
        grabPermissions: PointerHandler.CanTakeOverFromItems | PointerHandler.ApprovesTakeOverByAnything
        property real dragDx: 0
        onActiveChanged: {
            if (active) {
                dragDx = 0
                return
            }
            var w = Math.max(1, root.width)
            var dir = dragDx < 0 ? 1 : -1
            var next = root.page
            if (Math.abs(dragDx) > w * 0.16)
                next = root.page + dir
            root.goPage(next)
        }
        onActiveTranslationChanged: {
            if (!active)
                return
            dragDx = activeTranslation.x
        }
    }
}
