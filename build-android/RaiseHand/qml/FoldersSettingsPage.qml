import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal backRequested()

    property var folders: []
    property string openId: ""
    property string draft: ""

    function load() {
        var raw = App.prefs.getString("chat_folders") || "[]"
        var parsed = []
        try {
            parsed = JSON.parse(raw)
        } catch (e) {
            parsed = []
        }
        folders = Array.isArray(parsed) ? parsed : []
    }

    function save() {
        App.prefs.setString("chat_folders", JSON.stringify(folders))
        load()
    }

    function createFolder() {
        var title = draft.trim()
        if (title.length < 1)
            return
        var next = folders.slice()
        next.push({ id: "f" + Date.now(), title: title, peers: [], rules: [] })
        folders = next
        draft = ""
        save()
    }

    function renameFolder(id, title) {
        var name = String(title || "").trim()
        if (name.length < 1)
            return
        var next = []
        for (var i = 0; i < folders.length; ++i) {
            var folder = folders[i]
            if (folder.id !== id)
                next.push(folder)
            else
                next.push({ id: folder.id, title: name, peers: folder.peers || [], rules: folder.rules || [] })
        }
        folders = next
        save()
    }

    function moveFolder(id, dir) {
        var next = folders.slice()
        var index = -1
        for (var i = 0; i < next.length; ++i) {
            if (next[i].id === id)
                index = i
        }
        var to = index + dir
        if (index < 0 || to < 0 || to >= next.length)
            return
        var swap = next[index]
        next[index] = next[to]
        next[to] = swap
        folders = next
        save()
    }

    function removeFolder(id) {
        var next = []
        for (var i = 0; i < folders.length; ++i) {
            if (folders[i].id !== id)
                next.push(folders[i])
        }
        if (openId === id)
            openId = ""
        folders = next
        save()
    }

    function togglePeer(id, peerId) {
        var next = []
        for (var i = 0; i < folders.length; ++i) {
            var folder = folders[i]
            if (folder.id !== id) {
                next.push(folder)
                continue
            }
            var peers = (folder.peers || []).slice()
            var key = String(peerId)
            var at = -1
            for (var j = 0; j < peers.length; ++j) {
                if (String(peers[j]) === key)
                    at = j
            }
            if (at >= 0)
                peers.splice(at, 1)
            else
                peers.push(key)
            next.push({ id: folder.id, title: folder.title, peers: peers, rules: folder.rules || [] })
        }
        folders = next
        save()
    }

    function chatCount(folder) {
        var peers = (folder && folder.peers) ? folder.peers : []
        var n = 0
        for (var i = 0; i < peers.length; ++i) {
            if (String(peers[i]).indexOf("g:") !== 0)
                n += 1
        }
        return n
    }

    function hasPeer(folder, peerId) {
        var peers = (folder && folder.peers) ? folder.peers : []
        for (var i = 0; i < peers.length; ++i) {
            if (String(peers[i]) === String(peerId))
                return true
        }
        return false
    }

    function opened() {
        for (var i = 0; i < folders.length; ++i) {
            if (folders[i].id === openId)
                return folders[i]
        }
        return null
    }

    Component.onCompleted: load()
    Connections {
        target: App.prefs
        function onChanged() { root.load() }
    }

    Rectangle { anchors.fill: parent; color: PcBuild ? "transparent" : Theme.bg }

    function leaveFolders() {
        subtitleNote = "закрываю…"
        var item = header
        while (item) {
            if (item.depth !== undefined && item.pop !== undefined) {
                var view = item
                Qt.callLater(function() {
                    if (view.depth > 1)
                        view.pop()
                })
                return
            }
            item = item.parent
        }
        subtitleNote = "стек не найден"
    }

    property string subtitleNote: "Свои подборки чатов"

    PageHeader {
        id: header
        z: 5
        showBack: !PcBuild
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.topMargin: PcBuild ? 0 : 36
        anchors.leftMargin: Theme.pagePadding
        anchors.rightMargin: Theme.pagePadding
        title: "Папки"
        subtitle: root.subtitleNote
        onBackRequested: root.leaveFolders()
    }

    Flickable {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: header.bottom
        anchors.bottom: parent.bottom
        anchors.leftMargin: PcBuild ? 8 : Theme.pagePadding
        anchors.rightMargin: PcBuild ? 8 : Theme.pagePadding
        contentWidth: width
        contentHeight: body.implicitHeight + 24
        clip: true

        Column {
            id: body
            width: parent.width
            topPadding: 16
            spacing: 12

            Text {
                width: parent.width
                wrapMode: Text.Wrap
                text: "Сначала в списке чатов идут «Все» и «Непрочитанные». Дальше — папки. В папку попадают только те чаты, которые вы отметите."
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 14
            }

            RowLayout {
                width: parent.width
                spacing: 8
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 48
                    radius: 16
                    color: Theme.fieldBg
                    TextField {
                        id: nameField
                        anchors.fill: parent
                        anchors.leftMargin: 14
                        anchors.rightMargin: 14
                        placeholderText: "Название папки"
                        text: root.draft
                        color: Theme.ink
                        placeholderTextColor: Theme.hint
                        font.family: Theme.fontFamily
                        font.pixelSize: 16
                        verticalAlignment: TextInput.AlignVCenter
                        background: Item {}
                        onTextChanged: root.draft = text
                        onAccepted: root.createFolder()
                    }
                }
                Rectangle {
                    Layout.preferredWidth: label.implicitWidth + 28
                    Layout.preferredHeight: 48
                    radius: 16
                    color: Theme.primary
                    Text {
                        id: label
                        anchors.centerIn: parent
                        text: "Создать"
                        color: "#FFFFFF"
                        font.family: Theme.fontFamily
                        font.pixelSize: 15
                        font.weight: Font.DemiBold
                    }
                    MouseArea {
                        anchors.fill: parent
                        onClicked: root.createFolder()
                    }
                }
            }

            Repeater {
                model: root.folders
                delegate: Rectangle {
                    id: folderCard
                    required property var modelData
                    width: body.width
                    height: col.implicitHeight + 32
                    radius: 18
                    color: Theme.card

                        Column {
                        id: col
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: parent.top
                        anchors.margins: 16
                        spacing: 12

                        RowLayout {
                            width: parent.width
                            spacing: 12
                            Text {
                                Layout.fillWidth: true
                                text: modelData.title
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: 18
                                font.weight: Font.DemiBold
                                elide: Text.ElideRight
                            }
                            Text {
                                text: root.chatCount(modelData) + " чатов"
                                color: Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: 14
                            }
                        }
                        RowLayout {
                            width: parent.width
                            spacing: 16
                            Item {
                                Layout.preferredWidth: 48
                                Layout.preferredHeight: 48
                                AccentGlyph {
                                    anchors.centerIn: parent
                                    width: 24
                                    height: 24
                                    name: "arrow-up"
                                    tint: Theme.muted
                                }
                                MouseArea {
                                    anchors.fill: parent
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: root.moveFolder(folderCard.modelData.id, -1)
                                }
                            }
                            Item {
                                Layout.preferredWidth: 48
                                Layout.preferredHeight: 48
                                AccentGlyph {
                                    anchors.centerIn: parent
                                    width: 24
                                    height: 24
                                    name: "arrow-down"
                                    tint: Theme.muted
                                }
                                MouseArea {
                                    anchors.fill: parent
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: root.moveFolder(folderCard.modelData.id, 1)
                                }
                            }
                            Item {
                                Layout.preferredWidth: 48
                                Layout.preferredHeight: 48
                                AccentGlyph {
                                    anchors.centerIn: parent
                                    width: 24
                                    height: 24
                                    name: "folder"
                                    tint: root.openId === folderCard.modelData.id ? Theme.primary : Theme.muted
                                }
                                MouseArea {
                                    anchors.fill: parent
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: root.openId = root.openId === folderCard.modelData.id ? "" : folderCard.modelData.id
                                }
                            }
                            Item { Layout.fillWidth: true; Layout.preferredHeight: 48 }
                            Item {
                                Layout.preferredWidth: 48
                                Layout.preferredHeight: 48
                                AccentGlyph {
                                    anchors.centerIn: parent
                                    width: 24
                                    height: 24
                                    name: "trash"
                                    tint: Theme.danger
                                }
                                MouseArea {
                                    anchors.fill: parent
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: root.removeFolder(folderCard.modelData.id)
                                }
                            }
                        }

                            Column {
                            width: parent.width
                            visible: root.openId === modelData.id
                            spacing: 4
                            Rectangle {
                                width: parent.width
                                height: 40
                                radius: 12
                                color: Theme.fieldBg
                                TextField {
                                    anchors.fill: parent
                                    anchors.leftMargin: 12
                                    anchors.rightMargin: 12
                                    text: modelData.title
                                    color: Theme.ink
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 15
                                    verticalAlignment: TextInput.AlignVCenter
                                    background: Item {}
                                    onEditingFinished: root.renameFolder(modelData.id, text)
                                }
                            }
                            Repeater {
                                model: App.chats
                                delegate: Rectangle {
                                    required property int peerId
                                    required property string title
                                    required property bool favorites
                                    required property string avatarUrl
                                    visible: peerId !== 0 || favorites
                                    width: parent.width
                                    height: visible ? 56 : 0
                                    radius: 14
                                    color: root.hasPeer(folderCard.modelData, peerId) ? Theme.primarySoft : "transparent"
                                    property var card: visible && peerId > 0 ? App.chat.peerProfile(peerId) : ({})
                                    AvatarCircle {
                                        anchors.left: parent.left
                                        anchors.leftMargin: 8
                                        anchors.verticalCenter: parent.verticalCenter
                                        size: 36
                                        seed: peerId
                                        label: title
                                        imageSource: avatarUrl || (card.avatarUrl || "")
                                    }
                                    Column {
                                        anchors.left: parent.left
                                        anchors.right: pickMark.left
                                        anchors.leftMargin: 52
                                        anchors.rightMargin: 8
                                        anchors.verticalCenter: parent.verticalCenter
                                        spacing: 1
                                        Text {
                                            width: parent.width
                                            text: favorites ? "Избранное" : (card.displayName || title)
                                            color: Theme.ink
                                            font.family: Theme.fontFamily
                                            font.pixelSize: 15
                                            font.weight: Font.DemiBold
                                            elide: Text.ElideRight
                                        }
                                        Text {
                                            width: parent.width
                                            text: !App.online ? "ожидание сети" : (favorites ? "личные заметки" : (card.seen || "был(а) недавно"))
                                            color: card.seen === "в сети" ? Theme.primary : Theme.muted
                                            font.family: Theme.fontFamily
                                            font.pixelSize: 12
                                            elide: Text.ElideRight
                                        }
                                    }
                                    AccentGlyph {
                                        id: pickMark
                                        anchors.right: parent.right
                                        anchors.rightMargin: 12
                                        anchors.verticalCenter: parent.verticalCenter
                                        visible: root.hasPeer(folderCard.modelData, peerId)
                                        width: 16
                                        height: 16
                                        name: "check"
                                        tint: Theme.primary
                                    }
                                    MouseArea {
                                        anchors.fill: parent
                                        onClicked: root.togglePeer(folderCard.modelData.id, peerId)
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
