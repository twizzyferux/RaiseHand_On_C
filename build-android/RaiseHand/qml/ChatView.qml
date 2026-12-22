import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Effects
import QtQuick.Layouts
import QtQuick.Window
import RaiseHand

Item {
    id: root
    signal backRequested()
    signal profileRequested()
    signal questionsRequested()

    // свайп с левого края закрывает чат так же, как кнопка «назад»
    function dismiss() { backRequested(); return true }

    function localFileUrl(path) {
        return App.localFileUrl(path || "")
    }

    readonly property bool composeOpen: App.chat.replyToId > 0 || App.chat.editingMessageId > 0
    property int likeRev: 0
    property bool finding: false
    property string needle: ""
    property Item heldBubble: null
    onNeedleChanged: if (messageList) messageList.forceLayout()
    function membersLabel(n) {
        const n10 = n % 10
        const n100 = n % 100
        const word = (n10 === 1 && n100 !== 11) ? "участник"
            : (n10 >= 2 && n10 <= 4 && (n100 < 12 || n100 > 14)) ? "участника"
            : "участников"
        return n + " " + word
    }
    readonly property real composerH: (composeOpen ? 40 : 0) + (App.chat.activeIsGroup ? 52 : 0) + 56 + Theme.homePad

    Rectangle { anchors.fill: parent; color: Theme.bg }

    Connections {
        target: App.chat
        function onLikesChanged() { root.likeRev++ }
        function onChatSearchRequested() {
            root.finding = true
            root.needle = ""
        }
        function onRecordingChanged() {
            if (!App.chat.recording) {
                root.voiceLocked = false
                root.voiceFinger = false
                root.voiceDx = 0
                root.voiceDy = 0
            }
        }
    }

    FileDialog {
        id: attachDialog
        title: "Выберите файл"
        fileMode: FileDialog.OpenFile
        nameFilters: ["Все файлы (*)"]
        onAccepted: {
            const url = selectedFile.toString()
            if (root.isImageFile(url)) {
                if (App.chat.editingMessageId > 0)
                    App.chat.clearCompose()
                root.pendingPhoto = url
                input.forceActiveFocus()
            } else if (App.chat.sendAttachment(url, "")) {
                root.stickToEnd = true
                root.revealLatest()
            }
        }
    }

    property string pendingPhoto: ""
    property string viewerPath: ""
    property string viewerKind: ""
    property real viewerReveal: 0

    function openViewer(path, kind) {
        const first = String(path || "").split("\n")[0]
        if (!first.length)
            return
        viewerKind = kind || ""
        viewerPath = first
        viewerFade.to = 1
        viewerFade.restart()
        if (viewerKind === "video" || viewerKind === "audio")
            App.chat.playFile(first)
    }

    function closeViewer() {
        if (viewerKind === "video" || viewerKind === "audio")
            App.chat.stopVoice()
        viewerFade.to = 0
        viewerFade.restart()
    }

    NumberAnimation {
        id: viewerFade
        target: root
        property: "viewerReveal"
        duration: Theme.anim(180)
        easing.type: Easing.OutCubic
        onFinished: {
            if (root.viewerReveal < 0.05) {
                root.viewerPath = ""
                root.viewerKind = ""
            }
        }
    }

    function viewerName() {
        const s = viewerPath.replace(/\\/g, "/")
        const i = s.lastIndexOf("/")
        return i >= 0 ? s.slice(i + 1) : s
    }
    function isImageFile(url) {
        const s = String(url || "").split("?")[0].toLowerCase()
        return s.endsWith(".png") || s.endsWith(".jpg") || s.endsWith(".jpeg")
                || s.endsWith(".webp") || s.endsWith(".gif")
    }

    property bool peerTyping: false
    property bool selfTyping: false
    property bool voiceFinger: false
    property bool voiceLocked: false
    property bool voiceAbort: false
    property bool stickToEnd: true
    property real voiceDx: 0
    property real voiceDy: 0

    function beginVoiceHold() {
        if (root.voiceFinger || App.chat.recording || root.voiceLocked)
            return
        root.voiceFinger = true
        root.voiceAbort = false
        App.chat.startVoice()
    }

    function endVoiceHold() {
        const locked = root.voiceLocked
        const aborted = root.voiceAbort
        root.voiceAbort = false
        root.voiceFinger = false
        root.voiceDx = 0
        root.voiceDy = 0
        if (!locked && !aborted && App.chat.recording)
            App.chat.stopVoice()
    }

    function dropVoice() {
        root.voiceAbort = true
        root.voiceLocked = false
        root.voiceFinger = false
        root.voiceDx = 0
        root.voiceDy = 0
        App.chat.cancelVoice()
    }
    Timer {
        interval: 1200
        running: !App.chat.activeIsFavorites
        repeat: true
        onTriggered: root.peerTyping = App.chat.peerIsTyping()
    }
    Timer {
        id: typingOff
        interval: 3500
        onTriggered: {
            App.chat.setTyping(false)
            root.selfTyping = false
        }
    }

    Item {
        id: scene
        anchors.fill: parent

        Rectangle {
            anchors.fill: parent
            color: Theme.bg
        }

    AppList {
        id: messageList
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: bottomChrome.top
        clip: true
        interactive: !liftLayer.lifting
        model: App.messages
        spacing: 4
        // анимация y у AppList уводит новую строку в 0 — то есть наверх ленты
        add: Transition {
            NumberAnimation {
                property: "opacity"
                from: 0
                to: 1
                duration: Theme.anim(120)
                easing.type: Easing.OutCubic
            }
        }
        addDisplaced: Transition {}
        removeDisplaced: Transition {}
        readonly property real sideInset: PcBuild ? 28 : 12
        topMargin: PcBuild ? (root.finding ? 108 : 60) : Theme.safeTop + (root.finding ? 112 : 62)
        bottomMargin: 8
        leftMargin: sideInset
        rightMargin: sideInset

        delegate: Item {
            id: row
            property int seenId: -1
            property int liveId: model.messageId
            property bool rowReady: false
            Component.onCompleted: {
                rowReady = true
                greet()
            }
            onLiveIdChanged: if (rowReady) greet()
            function greet() {
                const id = liveId
                if (id <= 0 || id === seenId)
                    return
                const fresh = String(model.createdAt || "") === "сейчас"
                seenId = id
                if (fresh)
                    bubble.playArrive()
                else
                    bubble.arrive = 1
            }
            readonly property bool liked: root.likeRev >= 0 && App.chat.messageLiked(model.messageId)
            width: messageList.width - messageList.sideInset * 2
            readonly property bool callEvent: {
                const k = model.attachmentType || ""
                return k === "call" || k === "video_call"
            }
            height: hiddenHit ? 0 : (callEvent ? 36 : rowBody.implicitHeight + (liked ? 18 : 4))
            readonly property bool hiddenHit: {
                const q = root.needle.trim().toLowerCase()
                if (!q.length)
                    return false
                return (model.body || "").toLowerCase().indexOf(q) < 0
            }
            readonly property bool mine: model.mine
            readonly property bool showAvatar: App.chat.activeIsGroup && !mine
            readonly property real bubbleMax: Math.max(120, Math.min(PcBuild ? 520 : 10000, (messageList.width - 36) * 0.78))
            readonly property string bodyText: model.body || ""
            readonly property bool oneLine: {
                if ((model.attachmentPath || "").length > 0 || model.replyToId > 0)
                    return false
                if (bodyText.indexOf("\n") >= 0 || bodyText.length > 28)
                    return false
                return bodyText.split(" ").length <= 5
            }
            readonly property int cornerBase: Theme.radiusBubble <= 8 ? 8 : (Theme.radiusBubble >= 24 ? 22 : 16)
            readonly property int cornerTip: Theme.radiusBubble <= 8 ? 2 : (Theme.radiusBubble >= 24 ? 8 : 5)
            function clockText() {
                const s = (model.createdAt || "").trim()
                if (!s.length || s === "сейчас")
                    return s
                const sp = s.indexOf(" ")
                if (sp >= 0)
                    return s.slice(sp + 1, sp + 6)
                if (s.length >= 16)
                    return s.slice(11, 16)
                return s.length > 5 ? s.slice(0, 5) : s
            }

            Text {
                visible: callEvent && !hiddenHit
                width: parent.width - 24
                anchors.centerIn: parent
                horizontalAlignment: Text.AlignHCenter
                text: (model.body || "").length ? model.body : I18n.t("call_event")
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 13
                font.italic: false
                elide: Text.ElideRight
            }

            Row {
                id: rowBody
                visible: !callEvent
                anchors.left: mine ? undefined : parent.left
                anchors.right: mine ? parent.right : undefined
                spacing: 8
                layoutDirection: mine ? Qt.RightToLeft : Qt.LeftToRight

                AvatarCircle {
                    visible: showAvatar
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 2
                    seed: model.senderId
                    label: model.senderName || "?"
                    size: 32
                }
                Item {
                    visible: !showAvatar && App.chat.activeIsGroup && !mine
                    width: 32; height: 1
                }

                Column {
                    id: bubbleCol
                    spacing: 2
                    width: bubble.width

                    Text {
                        visible: showAvatar && (model.senderName || "").length
                        text: model.senderName
                        color: Theme.avatarTop(model.senderId)
                        font.family: Theme.fontFamily
                        font.pixelSize: 12
                        font.bold: true
                        font.italic: false
                        leftPadding: 4
                    }

                    Item {
                        id: bubble
                        property real arrive: 1
                        opacity: arrive
                        scale: 0.96 + 0.04 * arrive
                        transformOrigin: mine ? Item.BottomRight : Item.BottomLeft
                        function playArrive() {
                            arriveAnim.restart()
                        }
                        NumberAnimation {
                            id: arriveAnim
                            target: bubble
                            property: "arrive"
                            from: 0
                            to: 1
                            duration: Theme.anim(240)
                            easing.type: Easing.OutCubic
                        }
                        readonly property string kind: model.attachmentType || ""
                        readonly property bool hasAlbum: kind === "album"
                                                          && (model.attachmentPath || "").length > 0
                        readonly property var albumParts: hasAlbum ? String(model.attachmentPath).split("\n") : []
                        readonly property int albumRows: Math.max(1, Math.ceil(albumParts.length / 2))
                        readonly property real albumCell: Math.floor((photoW - 2) / 2)
                        readonly property bool albumCaption: hasAlbum && bodyText !== "" && bodyText !== "Фото"
                                                             && bodyText !== "Видео" && bodyText.indexOf(" фото") < 0
                                                             && bodyText.indexOf(" видео") < 0
                        readonly property bool hasPhoto: kind === "image"
                                                         && (model.attachmentPath || "").length > 0
                        readonly property bool gif: hasPhoto
                                                     && String(model.attachmentPath).toLowerCase().endsWith(".gif")
                        readonly property bool photoCaption: hasPhoto
                                                             && bodyText !== "" && bodyText !== "Фото"
                        readonly property bool photoOnly: hasPhoto && !photoCaption
                        readonly property real photoW: Math.min(bubbleMax, 268)
                        property real photoH: 210
                        readonly property int floorW: (kind === "voice" || kind === "audio"
                                                       || kind === "call" || kind === "video_call") ? 220 : 96
                        width: (hasPhoto || hasAlbum) ? photoW
                               : (kind === "file" ? Math.min(bubbleMax, 248)
                                  : Math.min(bubbleMax, Math.max(floorW, sizer.implicitWidth + 28)))
                        height: hasAlbum ? albumRows * albumCell + Math.max(0, albumRows - 1) * 2 + (albumCaption ? 28 : 0) + 22
                                         : (hasPhoto ? photoH + (photoCaption ? capBox.height : 0)
                                                     : inner.implicitHeight + 12)
                        clip: hasAlbum
                        Text {
                            id: sizer
                            visible: false
                            text: bodyText
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(15)
                        }
                        Rectangle {
                            anchors.fill: parent
                            visible: !bubble.hasPhoto && !bubble.hasAlbum
                            radius: Math.min(18, height / 2, width / 2)
                            color: mine ? Theme.bubbleOut : Theme.bubbleIn
                        }

                        Item {
                            id: photoStack
                            anchors.fill: parent
                            visible: bubble.hasPhoto

                            Item {
                                id: photoContent
                                anchors.fill: parent

                            Item {
                            id: photoFrame
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.top: parent.top
                            height: bubble.photoH

                            readonly property real leftR: {
                                const base = Math.min(cornerBase, bubble.width / 2, bubble.height / 2)
                                const tip = Math.min(cornerTip, base)
                                return mine ? base : tip
                            }
                            readonly property real rightR: {
                                const base = Math.min(cornerBase, bubble.width / 2, bubble.height / 2)
                                const tip = Math.min(cornerTip, base)
                                return mine ? tip : base
                            }

                            Rectangle {
                                anchors.fill: parent
                                color: mine ? Theme.bubbleOut : Theme.bubbleIn
                            }
                            Image {
                                id: photo
                                anchors.fill: parent
                                visible: !bubble.gif
                                asynchronous: true
                                smooth: true
                                cache: true
                                fillMode: Image.PreserveAspectCrop
                                sourceSize.width: 480
                                sourceSize.height: 480
                                source: bubble.hasPhoto && !bubble.gif ? root.localFileUrl(model.attachmentPath) : ""
                            }
                            Text {
                                visible: bubble.gif
                                anchors.centerIn: parent
                                text: "Гифка убрана"
                                color: Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: 14
                            }

                            Rectangle {
                                visible: bubble.photoOnly
                                anchors.right: parent.right
                                anchors.bottom: parent.bottom
                                anchors.rightMargin: 8
                                anchors.bottomMargin: 6
                                radius: 9
                                color: "#99000000"
                                width: photoMeta.implicitWidth + 12
                                height: 18
                                Row {
                                    id: photoMeta
                                    anchors.centerIn: parent
                                    spacing: 4
                                    Text {
                                        text: clockText()
                                        color: "white"
                                        font.family: Theme.fontFamily
                                        font.pixelSize: 12
                                    }
                                    ReceiptTicks {
                                        visible: mine
                                        read: !!model.read
                                        onOutgoing: true
                                        waiting: App.chat.pendingTick >= 0 && App.chat.messageWaiting(model.messageId, App.chat.activeIsGroup)
                                    }
                                }
                            }
                        }

                        Rectangle {
                            id: capBox
                            visible: bubble.photoCaption
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.top: photoFrame.bottom
                            height: capCol.implicitHeight + 8
                            color: mine ? Theme.bubbleOut : Theme.bubbleIn
                            Column {
                                id: capCol
                                x: 10
                                y: 6
                                width: capBox.width - 20
                                spacing: 2
                                Text {
                                    width: parent.width
                                    text: bodyText
                                    color: mine ? Theme.primaryText : Theme.ink
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.sp(15)
                                    wrapMode: Text.Wrap
                                }
                                Item {
                                    width: parent.width
                                    height: capTime.implicitHeight
                                    Row {
                                        id: capTime
                                        anchors.right: parent.right
                                        spacing: 5
                                        Text {
                                            visible: model.edited
                                            text: "изм."
                                            color: mine ? "#F4F0FF" : Theme.timeIn
                                            font.pixelSize: 11
                                            font.family: Theme.fontFamily
                                        }
                                        Text {
                                            visible: Theme.showMsgTime
                                            text: clockText()
                                            color: mine ? "#F4F0FF" : Theme.timeIn
                                            font.pixelSize: 12
                                            font.family: Theme.fontFamily
                                        }
                                        ReceiptTicks {
                                            visible: mine
                                            read: !!model.read
                                            onOutgoing: true
                                            waiting: App.chat.pendingTick >= 0 && App.chat.messageWaiting(model.messageId, App.chat.activeIsGroup)
                                        }
                                    }
                                }
                            }
                        }

                            } // photoContent
                        }

                        Item {
                            anchors.fill: parent
                            visible: bubble.hasAlbum
                            clip: true
                            Rectangle {
                                anchors.fill: parent
                                color: mine ? Theme.bubbleOut : Theme.bubbleIn
                            }
                            Grid {
                                id: albumGrid
                                width: parent.width
                                columns: 2
                                spacing: 2
                                Repeater {
                                    model: bubble.albumParts
                                    Item {
                                        width: bubble.albumCell
                                        height: bubble.albumCell
                                        clip: true
                                        readonly property string filePath: modelData
                                        readonly property bool movie: {
                                            const s = String(filePath).toLowerCase()
                                            return s.endsWith(".mp4") || s.endsWith(".mov") || s.endsWith(".webm")
                                        }
                                        Image {
                                            anchors.fill: parent
                                            visible: !parent.movie
                                            fillMode: Image.PreserveAspectCrop
                                            asynchronous: true
                                            source: root.localFileUrl(parent.filePath)
                                        }
                                        Rectangle {
                                            anchors.fill: parent
                                            visible: parent.movie
                                            color: "#1A1922"
                                        }
                                        Rectangle {
                                            anchors.fill: parent
                                            color: "transparent"
                                            border.width: 1
                                            border.color: "#CCFFFFFF"
                                        }
                                        Text {
                                            anchors.centerIn: parent
                                            visible: parent.movie
                                            text: "▶"
                                            color: "white"
                                            font.pixelSize: 18
                                        }
                                    }
                                }
                            }
                            Text {
                                visible: bubble.albumCaption
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.top: albumGrid.bottom
                                anchors.leftMargin: 10
                                anchors.rightMargin: 10
                                anchors.topMargin: 6
                                text: bodyText
                                color: mine ? "white" : Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(15)
                                elide: Text.ElideRight
                            }
                            Text {
                                anchors.right: parent.right
                                anchors.bottom: parent.bottom
                                anchors.rightMargin: 8
                                anchors.bottomMargin: 4
                                text: clockText()
                                color: mine ? "#F4F0FF" : Theme.timeIn
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                            }
                        }

                    Column {
                        id: inner
                        visible: !bubble.hasPhoto && !bubble.hasAlbum
                        x: 12
                        y: 6
                        width: Math.max(16, bubble.width - 24)
                        spacing: 2

                        Rectangle {
                            visible: model.replyToId > 0
                            width: parent.width
                            height: replyTxt.implicitHeight + 10
                            radius: 8
                            color: mine ? "#33FFFFFF" : "#226A5AC8"
                            Text {
                                id: replyTxt
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.verticalCenter: parent.verticalCenter
                                anchors.margins: 8
                                text: model.replyPreview || "ответ"
                                color: mine ? Theme.primaryText : Theme.primary
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                                elide: Text.ElideRight
                                maximumLineCount: 2
                                wrapMode: Text.Wrap
                            }
                        }

                        Text {
                            visible: App.prefs.getBool("link_preview") && (model.body || "").indexOf("http") >= 0
                            width: parent.width
                            text: {
                                const body = model.body || ""
                                const i = body.indexOf("http")
                                const chunk = body.slice(i).split(/\s/)[0]
                                return "Ссылка · " + chunk.replace(/^https?:\/\//, "").split("/")[0]
                            }
                            color: mine ? Theme.timeOut : Theme.primary
                            font.family: Theme.fontFamily
                            font.pixelSize: 12
                            elide: Text.ElideRight
                        }

                        SmoothImage {
                            visible: !bubble.hasPhoto
                                     && (model.attachmentType || "") === "image"
                                     && (model.attachmentPath || "").length > 0
                                     && !String(model.attachmentPath).toLowerCase().endsWith(".gif")
                                     && (mine || App.prefs.mediaAutodownloadAllowed())
                            width: parent.width
                            height: 160
                            fillMode: Image.PreserveAspectCrop
                            source: visible ? root.localFileUrl(model.attachmentPath) : ""
                            asynchronous: true
                        }

                        Item {
                            visible: (model.attachmentType || "") === "call" || (model.attachmentType || "") === "video_call"
                            width: parent.width
                            height: 22
                            Row {
                                spacing: 8
                                width: parent.width
                                SmoothImage {
                                    width: 20
                                    height: 20
                                    source: Theme.kit((model.attachmentType || "") === "video_call" ? "video" : "phone",
                                                      mine ? "onaccent" : "")
                                }
                                Text {
                                    text: model.body || "Звонок"
                                    color: mine ? Theme.primaryText : Theme.ink
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 14
                                    width: parent.width - 28
                                    height: 22
                                    verticalAlignment: Text.AlignVCenter
                                    elide: Text.ElideRight
                                }
                            }
                        }

                        Item {
                            id: clip
                            property string path: model.attachmentPath || ""
                            property bool voice: (model.attachmentType || "") === "voice"
                            property bool active: clip.path.length > 0 && App.chat.playingPath === clip.path
                            property int dur: {
                                if (clip.active && App.chat.playDurMs > 0)
                                    return App.chat.playDurMs
                                return clip.voice ? App.chat.voiceFileMs(clip.path) : 0
                            }
                            property real ratio: clip.dur > 0 ? Math.min(1, App.chat.playMs / clip.dur) : 0
                            visible: clip.voice || (model.attachmentType || "") === "audio"
                            width: parent.width
                            height: 36

                            Rectangle {
                                id: playCap
                                width: 32
                                height: 32
                                radius: 16
                                anchors.verticalCenter: parent.verticalCenter
                                color: mine ? Theme.primaryText : Theme.primary
                                scale: playPress.pressed ? 0.9 : (clip.active && App.chat.playing ? 1.04 : 1)
                                Behavior on scale { NumberAnimation { duration: Theme.anim(140); easing.type: Easing.OutCubic } }
                                AccentGlyph {
                                    anchors.centerIn: parent
                                    width: 16
                                    height: 16
                                    name: clip.active && App.chat.playing ? "pause" : "play"
                                    tint: mine ? Theme.primary : "#FFFFFF"
                                }
                                MouseArea {
                                    id: playPress
                                    anchors.fill: parent
                                    onClicked: App.chat.togglePlay(clip.path)
                                }
                            }

                            Item {
                                id: wave
                                anchors.left: playCap.right
                                anchors.right: clipTime.left
                                anchors.verticalCenter: parent.verticalCenter
                                anchors.leftMargin: 8
                                anchors.rightMargin: 8
                                height: 22
                                clip: true
                                readonly property int bars: Math.max(8, Math.floor((width + 2) / 5))
                                readonly property bool playing: clip.active
                                readonly property real playRatio: clip.ratio
                                Row {
                                    anchors.left: parent.left
                                    anchors.bottom: parent.bottom
                                    height: 22
                                    spacing: 2
                                    Repeater {
                                        model: wave.bars
                                        delegate: Item {
                                            required property int index
                                            width: 3
                                            height: 22
                                            Rectangle {
                                                anchors.horizontalCenter: parent.horizontalCenter
                                                anchors.bottom: parent.bottom
                                                width: 3
                                                radius: 1.5
                                                readonly property real baseH: 5 + ((index * 5 + 3) % 6) * 2
                                                readonly property bool head: wave.playing && wave.bars > 0
                                                    && Math.abs((index / wave.bars) - wave.playRatio) < 0.08
                                                height: head ? baseH + 7 : baseH
                                                color: (wave.bars > 0 && (index / wave.bars) < wave.playRatio)
                                                       ? (mine ? "white" : Theme.primary)
                                                       : (mine ? "#FFFFFF66" : Theme.hint)
                                                Behavior on height { NumberAnimation { duration: Theme.anim(90); easing.type: Easing.OutCubic } }
                                            }
                                        }
                                    }
                                }
                                MouseArea {
                                    anchors.fill: parent
                                    onClicked: (mouse) => App.chat.seekPlay(clip.path, mouse.x / Math.max(1, width))
                                }
                            }

                            Text {
                                id: clipTime
                                anchors.right: parent.right
                                anchors.verticalCenter: parent.verticalCenter
                                width: 36
                                horizontalAlignment: Text.AlignRight
                                text: {
                                    if (clip.active)
                                        return root.clipClock(App.chat.playMs)
                                    if (clip.voice) {
                                        const body = model.body || ""
                                        if (body.indexOf(":") > 0 && body.length <= 5)
                                            return body
                                        return root.clipClock(clip.dur)
                                    }
                                    return model.body || "Музыка"
                                }
                                color: mine ? Theme.primaryText : Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                            }
                        }

                        Item {
                            visible: (model.attachmentType || "") === "file"
                                     && (model.attachmentPath || "").length > 0
                            width: parent.width
                            height: Math.max(44, fileNameCol.implicitHeight)
                            Rectangle {
                                width: 44
                                height: 44
                                radius: 22
                                anchors.verticalCenter: parent.verticalCenter
                                color: mine ? "white" : Theme.fieldBg
                                AccentGlyph {
                                    anchors.centerIn: parent
                                    width: 22
                                    height: 22
                                    name: "file"
                                    tint: mine ? Theme.bubbleOut : Theme.ink
                                }
                            }
                            Column {
                                id: fileNameCol
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.leftMargin: 54
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: 2
                                Text {
                                    width: parent.width
                                    text: {
                                        const named = String(model.body || "").trim()
                                        if (named.length > 0 && named !== "Файл")
                                            return named
                                        const clean = String(model.attachmentPath || "").split("?")[0].replace(/\\/g, "/")
                                        const slash = clean.lastIndexOf("/")
                                        const last = slash >= 0 ? clean.slice(slash + 1) : clean
                                        return last.length > 0 ? last : "Файл"
                                    }
                                    color: mine ? "white" : Theme.ink
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 16
                                    font.weight: Font.DemiBold
                                    font.italic: false
                                    elide: Text.ElideMiddle
                                    maximumLineCount: 2
                                    wrapMode: Text.Wrap
                                }
                                Text {
                                    readonly property string bytes: App.chat.fileBytes(model.attachmentPath || "")
                                    visible: bytes.length > 0
                                    width: parent.width
                                    text: bytes
                                    color: mine ? "#D0FFFFFF" : Theme.muted
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 13
                                    font.italic: false
                                }
                            }
                        }

                        Item {
                            visible: (model.attachmentType || "") === "video"
                                     && (model.attachmentPath || "").length > 0
                            width: parent.width
                            height: 48
                            Rectangle {
                                width: 44
                                height: 44
                                radius: 22
                                anchors.verticalCenter: parent.verticalCenter
                                color: mine ? "white" : Theme.fieldBg
                                AccentGlyph {
                                    anchors.centerIn: parent
                                    width: 18
                                    height: 18
                                    name: "play"
                                    tint: mine ? Theme.bubbleOut : Theme.primary
                                }
                            }
                            Column {
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.leftMargin: 54
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: 2
                                Text {
                                    width: parent.width
                                    text: {
                                        const named = String(model.body || "").trim()
                                        if (named.length > 0 && named !== "Видео")
                                            return named
                                        return "Видео"
                                    }
                                    color: mine ? "white" : Theme.ink
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 16
                                    font.weight: Font.DemiBold
                                    elide: Text.ElideMiddle
                                }
                                Text {
                                    width: parent.width
                                    text: "Смотреть в RaiseHand"
                                    color: mine ? "#D0FFFFFF" : Theme.muted
                                    font.family: Theme.fontFamily
                                    font.pixelSize: 13
                                }
                            }
                        }

                        Text {
                            width: parent.width
                            visible: (model.attachmentType || "") === "image"
                                     && (model.attachmentPath || "").length > 0
                                     && !mine && !App.prefs.mediaAutodownloadAllowed()
                            text: "Фото не загружено: автозагрузка выключена"
                            color: mine ? Theme.timeOut : Theme.muted
                            font.family: Theme.fontFamily
                            font.pixelSize: 13
                            wrapMode: Text.Wrap
                        }

                        Text {
                            width: parent.width
                            visible: (!(model.attachmentPath || "").length || (model.attachmentType || "") === "image")
                                     && (model.attachmentType || "") !== "call"
                                     && (model.attachmentType || "") !== "video_call"
                            text: model.body
                            color: mine ? Theme.primaryText : Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(15)
                            wrapMode: Text.Wrap
                        }

                        Item {
                            width: parent.width
                            height: timeRow.implicitHeight
                            Row {
                            id: timeRow
                            anchors.right: parent.right
                            spacing: 5
                            Text {
                                visible: model.edited
                                text: "изм."
                                color: mine ? "#F4F0FF" : Theme.timeIn
                                font.pixelSize: 11
                                font.family: Theme.fontFamily
                            }
                            Text {
                                visible: Theme.showMsgTime
                                text: clockText()
                                color: mine ? "#F4F0FF" : Theme.timeIn
                                font.pixelSize: 12
                                font.family: Theme.fontFamily
                            }
                            ReceiptTicks {
                                visible: mine
                                read: !!model.read
                                onOutgoing: true
                                waiting: App.chat.pendingTick >= 0 && App.chat.messageWaiting(model.messageId, App.chat.activeIsGroup)
                            }
                            }
                        }
                    }

                    MouseArea {
                        id: bubbleHit
                        anchors.fill: parent
                        acceptedButtons: Qt.RightButton | Qt.LeftButton
                        property real pressX: 0
                        property real pressY: 0
                        function overItem(item, mouse) {
                            if (!item || !item.visible)
                                return false
                            const p = item.mapFromItem(bubbleHit, mouse.x, mouse.y)
                            return p.x >= 0 && p.y >= 0 && p.x <= item.width && p.y <= item.height
                        }
                        onPressed: (mouse) => { pressX = mouse.x; pressY = mouse.y }
                        onPressAndHold: {
                            const at = { "x": pressX, "y": pressY }
                            if (clip.visible && (overItem(playCap, at) || overItem(wave, at)))
                                return
                            root.openMsgMenu(bubble, model.messageId, model.body, mine, model.attachmentType || "")
                        }
                        onClicked: (mouse) => {
                            if (mouse.button === Qt.RightButton) {
                                root.openMsgMenu(bubble, model.messageId, model.body, mine, model.attachmentType || "")
                                return
                            }
                            if (!clip.visible) {
                                const kind = model.attachmentType || ""
                                const path = model.attachmentPath || ""
                                if (path.length && (kind === "file" || kind === "image" || kind === "video" || kind === "audio"))
                                    root.openViewer(path, kind)
                                return
                            }
                            if (overItem(playCap, mouse)) {
                                App.chat.togglePlay(clip.path)
                                return
                            }
                            if (overItem(wave, mouse)) {
                                const w = wave.mapFromItem(bubbleHit, mouse.x, mouse.y)
                                App.chat.seekPlay(clip.path, w.x / Math.max(1, wave.width))
                            }
                        }
                        onReleased: (mouse) => {
                            if (App.prefs.getBool("swipe") && mouse.x - pressX > 56)
                                App.chat.setReplyTo(model.messageId, model.body)
                        }
                        onDoubleClicked: (mouse) => {
                            if (clip.visible && (overItem(playCap, mouse) || overItem(wave, mouse)))
                                return
                            if (App.prefs.getBool("double_tap"))
                                App.chat.toggleMessageLike(model.messageId)
                        }
                    }

                    Item {
                        id: reactChip
                        visible: liked
                        z: 6
                        width: Math.max(28, reactGlyph.implicitWidth + 14)
                        height: 22
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: -12
                        anchors.left: mine ? parent.left : undefined
                        anchors.right: mine ? undefined : parent.right
                        anchors.leftMargin: 10
                        anchors.rightMargin: 10
                        Rectangle {
                            anchors.fill: parent
                            radius: 11
                            color: Theme.card
                            border.width: 1
                            border.color: Theme.stroke
                            Text {
                                id: reactGlyph
                                anchors.centerIn: parent
                                text: App.chat.messageReaction(model.messageId)
                                font.family: "Segoe UI Emoji"
                                font.pixelSize: 15
                                font.italic: false
                            }
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: App.chat.setMessageReaction(model.messageId, App.chat.myReaction(model.messageId) || reactGlyph.text)
                        }
                    }

                    } // bubble
                } // bubbleCol
            } // rowBody
        }

        onMovementEnded: root.stickToEnd = atYEnd
            || contentHeight <= height + 4
            || contentY >= contentHeight - height - bottomChrome.height - 32
        onCountChanged: root.revealLatest()
        Component.onCompleted: positionViewAtEnd()
    }

    // Floating header
    Item {
        id: headerBar
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        height: PcBuild ? 56 : Theme.safeTop + 58
        z: 2

        Rectangle {
            visible: PcBuild
            anchors.fill: parent
            color: Theme.dark ? "#17161C" : "#FFFFFF"
            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: 1
                color: Theme.divider
            }
        }

        RowLayout {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.leftMargin: PcBuild ? 16 : 12
            anchors.rightMargin: PcBuild ? 8 : 12
            anchors.verticalCenter: PcBuild ? parent.verticalCenter : undefined
            anchors.bottom: PcBuild ? undefined : parent.bottom
            height: PcBuild ? 44 : 50
            spacing: 10

            KitIconButton {
                visible: !PcBuild
                iconName: "back"
                chrome: true
                backdrop: messageList
                onClicked: root.backRequested()
            }

            SoftCard {
                id: peerCard
                visible: !PcBuild
                Layout.fillWidth: true
                Layout.preferredHeight: 50
                cardRadius: 25
                liquid: true
                chrome: true
                backdrop: messageList
                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 7
                    anchors.rightMargin: 14
                    spacing: 8
                    Item {
                        Layout.preferredWidth: 36
                        Layout.preferredHeight: 36
                        AvatarCircle {
                            anchors.fill: parent
                            visible: !App.chat.activeIsFavorites
                            seed: App.chat.activeIsGroup ? App.chat.activeGroupId : App.chat.activePeerId
                            label: (!App.chat.activeIsGroup
                                    && App.prefs.privacyFor(App.chat.activePeerPublicId || "").hide_avatar)
                                   ? "?" : App.chat.activePeerName
                            imageSource: {
                                if (App.chat.activeIsGroup) {
                                    const card = App.chat.groupProfile()
                                    return (card && card.avatarUrl) ? card.avatarUrl : ""
                                }
                                if (App.chat.activePeerId <= 0)
                                    return ""
                                const card = App.chat.peerProfile(App.chat.activePeerId)
                                return (card && card.avatarUrl) ? card.avatarUrl : ""
                            }
                            size: 36
                        }
                        FavoritesAvatar {
                            anchors.fill: parent
                            visible: App.chat.activeIsFavorites
                            size: 36
                        }
                    }
                    Item {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Text {
                            id: nameLine
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.bottom: parent.verticalCenter
                            text: App.chat.activePeerName
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 16
                            font.weight: Font.DemiBold
                            elide: Text.ElideRight
                        }
                        Text {
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.top: nameLine.bottom
                            visible: text.length > 0
                            text: {
                                if (!App.online && !App.chat.activeIsFavorites)
                                    return "ожидание сети"
                                if (root.peerTyping)
                                    return "печатает…"
                                if (root.selfTyping)
                                    return "вы печатаете…"
                                if (App.chat.activeIsGroup)
                                    return root.membersLabel(App.chat.activeGroupMembers)
                                if (App.chat.activeIsFavorites)
                                    return "личные заметки"
                                return App.chat.activePeerStatus
                            }
                            color: Theme.muted
                            font.family: Theme.fontFamily
                            font.pixelSize: 13
                            elide: Text.ElideRight
                        }
                    }
                }
                MouseArea {
                    anchors.fill: parent
                    z: 3
                    enabled: App.chat.activePeerId > 0 || App.chat.activeIsGroup
                    onClicked: root.profileRequested()
                }
            }

            Item {
                visible: PcBuild
                Layout.fillWidth: true
                Layout.preferredHeight: 44
                Layout.alignment: Qt.AlignVCenter

                Item {
                    id: peerAvatar
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    width: 40
                    height: 40
                    AvatarCircle {
                        anchors.fill: parent
                        visible: !App.chat.activeIsFavorites
                        seed: App.chat.activeIsGroup ? App.chat.activeGroupId : App.chat.activePeerId
                        label: (!App.chat.activeIsGroup
                                && App.prefs.privacyFor(App.chat.activePeerPublicId || "").hide_avatar)
                               ? "?" : App.chat.activePeerName
                        imageSource: {
                            if (App.chat.activeIsGroup) {
                                const card = App.chat.groupProfile()
                                return (card && card.avatarUrl) ? card.avatarUrl : ""
                            }
                            if (App.chat.activePeerId <= 0)
                                return ""
                            const card = App.chat.peerProfile(App.chat.activePeerId)
                            return (card && card.avatarUrl) ? card.avatarUrl : ""
                        }
                        size: 40
                    }
                    FavoritesAvatar {
                        anchors.fill: parent
                        visible: App.chat.activeIsFavorites
                        size: 40
                    }
                }

                Column {
                    anchors.left: peerAvatar.right
                    anchors.right: parent.right
                    anchors.leftMargin: 10
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 1
                    Text {
                        width: parent.width
                        text: App.chat.activePeerName
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: 16
                        font.weight: Font.DemiBold
                        font.italic: false
                        elide: Text.ElideRight
                    }
                    Text {
                        width: parent.width
                        visible: text.length > 0
                        text: {
                            if (!App.online && !App.chat.activeIsFavorites)
                                return "ожидание сети"
                            if (root.peerTyping)
                                return "печатает…"
                            if (root.selfTyping)
                                return "вы печатаете…"
                            if (App.chat.activeIsGroup)
                                return root.membersLabel(App.chat.activeGroupMembers)
                            if (App.chat.activeIsFavorites)
                                return "личные заметки"
                            return App.chat.activePeerStatus
                        }
                        color: Theme.muted
                        font.family: Theme.fontFamily
                        font.pixelSize: 13
                        font.italic: false
                        elide: Text.ElideRight
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    enabled: App.chat.activePeerId > 0 || App.chat.activeIsGroup
                    onClicked: root.profileRequested()
                }
            }

            KitIconButton {
                id: moreBtn
                Layout.alignment: Qt.AlignVCenter
                Layout.preferredWidth: PcBuild ? 40 : 48
                Layout.preferredHeight: PcBuild ? 40 : 48
                width: PcBuild ? 40 : 48
                height: PcBuild ? 40 : 48
                iconName: "more"
                chrome: !PcBuild
                backdrop: PcBuild ? null : messageList
                onClicked: {
                    const host = headerMenu.parent || root
                    const at = moreBtn.mapToItem(host, 0, moreBtn.height)
                    let mx = at.x + moreBtn.width - headerMenu.width
                    let my = at.y + 6
                    if (mx < 8)
                        mx = 8
                    if (mx + headerMenu.width > host.width - 8)
                        mx = Math.max(8, host.width - headerMenu.width - 8)
                    if (my + headerMenu.height > host.height - 8)
                        my = Math.max(8, at.y - headerMenu.height - 6)
                    headerMenu.x = mx
                    headerMenu.y = my
                    headerMenu.open()
                }
            }
        }
    }

    AppPopup {
        id: headerMenu
        z: 30
        padding: 6
        modal: true
        dim: false
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        width: 200
        height: headerCol.implicitHeight + 12
        background: Rectangle {
            radius: 16
            color: Theme.card
            border.width: 1
            border.color: Theme.dark ? "#24FFFFFF" : "#4AD5D0C8"
        }
        Column {
            id: headerCol
            width: 188
            spacing: 2
            Item {
                width: parent.width
                height: 44
                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 12
                    text: I18n.t("menu_profile")
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        headerMenu.close()
                        root.profileRequested()
                    }
                }
            }
            Item {
                visible: App.chat.activePeerId > 0 && !App.chat.activeIsFavorites
                width: parent.width
                height: visible ? 44 : 0
                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 12
                    text: "Звонок"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                }
                MouseArea {
                    anchors.fill: parent
                    enabled: parent.visible
                    onClicked: {
                        headerMenu.close()
                        App.call.start(App.chat.activePeerId, App.chat.activePeerName, false)
                    }
                }
            }
            Item {
                visible: App.chat.activePeerId > 0 && !App.chat.activeIsFavorites
                width: parent.width
                height: visible ? 44 : 0
                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 12
                    text: "Видеозвонок"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                }
                MouseArea {
                    anchors.fill: parent
                    enabled: parent.visible
                    onClicked: {
                        headerMenu.close()
                        App.call.start(App.chat.activePeerId, App.chat.activePeerName, true)
                    }
                }
            }
            Item {
                visible: !App.chat.activeIsFavorites && !App.chat.activeIsGroup && App.chat.activePeerId > 0
                width: parent.width
                height: visible ? 44 : 0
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
                    enabled: parent.visible
                    onClicked: {
                        headerMenu.close()
                        folderMenu.reload()
                        const host = folderMenu.parent || root
                        const at = moreBtn.mapToItem(host, 0, moreBtn.height)
                        folderMenu.x = Math.max(8, Math.min(at.x, host.width - folderMenu.width - 8))
                        folderMenu.y = Math.min(at.y + 6, Math.max(8, host.height - folderMenu.height - 8))
                        folderMenu.open()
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
                    text: I18n.t("menu_search")
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        headerMenu.close()
                        root.finding = true
                    }
                }
            }
        }
    }

    AppPopup {
        id: folderMenu
        z: 31
        padding: 8
        modal: true
        dim: false
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        width: 240
        height: Math.min(320, folderCol.implicitHeight + 16)
        property var folders: []
        function memberKey() {
            if (App.chat.activeIsGroup)
                return "g:" + App.chat.activeGroupId
            return String(App.chat.activePeerId)
        }
        function reload() {
            var raw = App.prefs.getString("chat_folders") || "[]"
            var parsed = []
            try { parsed = JSON.parse(raw) } catch (e) { parsed = [] }
            folders = Array.isArray(parsed) ? parsed : []
        }
        function contains(folder) {
            var peers = (folder && folder.peers) ? folder.peers : []
            for (var i = 0; i < peers.length; ++i) {
                if (String(peers[i]) === folderMenu.memberKey())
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
                    if (String(peers[j]) === folderMenu.memberKey())
                        at = j
                }
                if (at >= 0)
                    peers.splice(at, 1)
                else
                    peers.push(folderMenu.memberKey())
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
            id: folderCol
            width: 224
            spacing: 2
            Text {
                width: parent.width
                leftPadding: 8
                topPadding: 4
                bottomPadding: 6
                text: folderMenu.folders.length ? "В какие папки входит" : "Сначала создайте папку в настройках"
                wrapMode: Text.Wrap
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 13
            }
            Repeater {
                model: folderMenu.folders
                delegate: Item {
                    required property var modelData
                    width: folderCol.width
                    height: 40
                    Row {
                        anchors.fill: parent
                        anchors.leftMargin: 8
                        anchors.rightMargin: 8
                        spacing: 8
                        AccentGlyph {
                            anchors.verticalCenter: parent.verticalCenter
                            width: 16
                            height: 16
                            name: "check"
                            visible: folderMenu.contains(modelData)
                            tint: Theme.primary
                        }
                        Text {
                            anchors.verticalCenter: parent.verticalCenter
                            width: parent.width - 28
                            text: modelData.title
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                            elide: Text.ElideRight
                        }
                    }
                    MouseArea {
                        anchors.fill: parent
                        onClicked: folderMenu.toggle(modelData)
                    }
                }
            }
        }
    }

    Rectangle {
        visible: root.finding
        z: 8
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.topMargin: PcBuild ? 64 : Theme.safeTop + 62
        anchors.leftMargin: 12
        anchors.rightMargin: 12
        height: 44
        radius: 14
        color: Theme.fieldBg
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 12
            anchors.rightMargin: 8
            spacing: 8
            TextField {
                id: findField
                Layout.fillWidth: true
                Layout.preferredHeight: 44
                placeholderText: "Найти в чате"
                color: Theme.ink
                placeholderTextColor: Theme.hint
                font.family: Theme.fontFamily
                font.pixelSize: 15
                font.italic: false
                verticalAlignment: TextInput.AlignVCenter
                background: Item {}
                onTextChanged: root.needle = text
            }
            KitIconButton {
                Layout.preferredWidth: 32
                Layout.preferredHeight: 32
                Layout.alignment: Qt.AlignVCenter
                width: 32
                height: 32
                iconName: "close"
                iconSize: 16
                onClicked: {
                    root.finding = false
                    root.needle = ""
                    findField.text = ""
                }
            }
        }
    }

    // Bottom chrome: не пересекается с ListView (иначе клики «съедает» список)
    Item {
        id: bottomChrome
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: bottomCol.implicitHeight + (PcBuild ? 18 : Theme.homePad)
        z: 20

        MouseArea {
            z: -1
            anchors.fill: parent
            onClicked: { /* не пропускать клик в ListView */ }
        }

        Column {
            id: bottomCol
            z: 1
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.leftMargin: 10
            anchors.rightMargin: 10
            anchors.topMargin: 6
            spacing: 6

            Item {
                visible: App.chat.activeIsGroup
                width: parent.width
                height: 52
                Rectangle {
                    anchors.fill: parent
                    radius: 16
                    color: Theme.primary
                }
                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 16
                    anchors.rightMargin: 16
                    spacing: 8
                    Text {
                        Layout.fillWidth: true
                        text: "Вопросы"
                        color: Theme.primaryText
                        font.family: Theme.fontFamily
                        font.pixelSize: 17
                        font.weight: Font.DemiBold
                        elide: Text.ElideRight
                    }
                    Text {
                        text: App.chat.questionsCount + " · открыть"
                        color: Theme.primaryText
                        font.family: Theme.fontFamily
                        font.pixelSize: 14
                        font.weight: Font.DemiBold
                    }
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: root.questionsRequested()
                }
            }

            SoftCard {
                visible: root.composeOpen
                width: parent.width
                height: 36
                cardRadius: 12
                color: Theme.bubbleIn
                elevated: false
                Text {
                    anchors.left: parent.left
                    anchors.right: closeCompose.left
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.leftMargin: 12
                    anchors.rightMargin: 8
                    text: App.chat.editingMessageId > 0
                          ? "Редактирование"
                          : ("Ответ: " + (App.chat.replyPreview || ""))
                    color: Theme.primary
                    font.family: Theme.fontFamily
                    font.pixelSize: 12
                    elide: Text.ElideRight
                }
                KitIconButton {
                    id: closeCompose
                    anchors.right: parent.right
                    anchors.rightMargin: 4
                    anchors.verticalCenter: parent.verticalCenter
                    width: 32; height: 32
                    iconSize: 14
                    iconName: "close"
                    onClicked: {
                        App.chat.clearCompose()
                        input.text = ""
                    }
                }
            }

            Text {
                visible: App.chat.lastError.length > 0
                width: parent.width
                text: App.chat.lastError
                color: Theme.danger
                font.family: Theme.fontFamily
                font.pixelSize: 12
                wrapMode: Text.WordWrap
            }
            Timer {
                interval: 2500
                repeat: false
                running: App.chat.lastError.length > 0
                onTriggered: App.chat.clearError()
            }

            Rectangle {
                visible: root.pendingPhoto.length > 0
                width: parent.width
                height: visible ? 56 : 0
                radius: 16
                color: Theme.fieldBg
                Image {
                    id: pendingThumb
                    anchors.left: parent.left
                    anchors.leftMargin: 6
                    anchors.verticalCenter: parent.verticalCenter
                    width: 44
                    height: 44
                    fillMode: Image.PreserveAspectCrop
                    asynchronous: false
                    source: root.pendingPhoto
                }
                Text {
                    anchors.left: pendingThumb.right
                    anchors.right: pendingClose.left
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.leftMargin: 10
                    anchors.rightMargin: 8
                    text: input.text.trim().length > 0 ? "Уйдёт вместе с текстом" : "Можно добавить подпись"
                    color: Theme.muted
                    font.family: Theme.fontFamily
                    font.pixelSize: 13
                    elide: Text.ElideRight
                }
                KitIconButton {
                    id: pendingClose
                    anchors.right: parent.right
                    anchors.rightMargin: 4
                    anchors.verticalCenter: parent.verticalCenter
                    width: 32
                    height: 32
                    iconSize: 14
                    iconName: "close"
                    onClicked: root.pendingPhoto = ""
                }
            }

            Item {
                width: parent.width
                height: 48

                KitIconButton {
                    id: attachBtn
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    iconName: root.voiceLocked ? "close" : "attach"
                    chrome: true
                    backdrop: null
                    onClicked: {
                        if (root.voiceLocked)
                            root.dropVoice()
                        else if (PcBuild)
                            attachDialog.open()
                        else
                            mediaSheet.open()
                    }
                }

                Item {
                    id: actionSlot
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    width: 48
                    height: 48
                    readonly property bool showSend: input.text.trim().length > 0
                                                      || App.chat.editingMessageId > 0
                                                      || root.voiceLocked
                                                      || root.pendingPhoto.length > 0

                    KitIconButton {
                        id: voiceBtn
                        anchors.centerIn: parent
                        visible: !App.chat.activeIsGroup
                        opacity: !visible || actionSlot.showSend ? 0 : 1
                        scale: actionSlot.showSend ? 0.7 : ((root.voiceFinger || App.chat.recording) ? 1.22 : 1)
                        enabled: opacity > 0.4
                        iconName: "mic"
                        filled: true
                        chrome: true
                        iconSize: 22
                        backdrop: null
                        transform: Translate {
                            x: root.voiceFinger ? root.voiceDx : 0
                            y: root.voiceFinger ? root.voiceDy : 0
                            Behavior on x { enabled: !root.voiceFinger; NumberAnimation { duration: Theme.anim(220); easing.type: Easing.OutCubic } }
                            Behavior on y { enabled: !root.voiceFinger; NumberAnimation { duration: Theme.anim(220); easing.type: Easing.OutCubic } }
                        }
                        Behavior on opacity { NumberAnimation { duration: Theme.anim(180); easing.type: Easing.OutCubic } }
                        Behavior on scale { NumberAnimation { duration: Theme.anim(180); easing.type: Easing.OutCubic } }
                    }

                    MouseArea {
                        anchors.fill: parent
                        z: 4
                        enabled: !actionSlot.showSend
                        preventStealing: true
                        onPressed: (mouse) => {
                            holdPress.px = mouse.x
                            holdPress.py = mouse.y
                            root.beginVoiceHold()
                        }
                        onPositionChanged: (mouse) => {
                            if (root.voiceAbort || root.voiceLocked || !root.voiceFinger)
                                return
                            root.voiceDx = mouse.x - holdPress.px
                            root.voiceDy = mouse.y - holdPress.py
                            if (root.voiceDx <= -88) {
                                root.voiceAbort = true
                                root.dropVoice()
                                return
                            }
                            if (-root.voiceDy >= 72) {
                                root.voiceLocked = true
                                root.voiceFinger = false
                                root.voiceDx = 0
                                root.voiceDy = 0
                            }
                        }
                        onReleased: root.endVoiceHold()
                        onCanceled: root.endVoiceHold()

                        QtObject { id: holdPress; property real px: 0; property real py: 0 }
                    }

                    KitIconButton {
                        id: sendBtn
                        anchors.centerIn: parent
                        visible: App.chat.activeIsGroup || actionSlot.showSend
                        opacity: (App.chat.activeIsGroup || actionSlot.showSend) ? 1 : 0
                        scale: (App.chat.activeIsGroup || actionSlot.showSend) ? 1 : 0.7
                        enabled: App.chat.activeIsGroup || actionSlot.showSend
                        iconName: "send"
                        filled: true
                        chrome: true
                        iconSize: 20
                        backdrop: null
                        Behavior on opacity { NumberAnimation { duration: Theme.anim(180); easing.type: Easing.OutCubic } }
                        onClicked: {
                            if (App.chat.recording)
                                App.chat.stopVoice()
                            else
                                root.send()
                        }
                    }
                }

                SoftCard {
                    anchors.left: attachBtn.right
                    anchors.right: actionSlot.left
                    anchors.leftMargin: 8
                    anchors.rightMargin: 8
                    anchors.verticalCenter: parent.verticalCenter
                    height: 44
                    cardRadius: 22
                    liquid: true
                    chrome: true
                    elevated: false
                    color: Theme.card
                    backdrop: PcBuild ? null : messageList

                    Text {
                        anchors.fill: input
                        visible: input.text.length === 0 && input.opacity > 0.2
                        verticalAlignment: Text.AlignVCenter
                        elide: Text.ElideRight
                        text: root.pendingPhoto.length > 0
                              ? "Подпись"
                              : (App.chat.editingMessageId > 0 ? "Изменить сообщение" : I18n.t("composer_hint"))
                        color: Theme.hint
                        font.family: Theme.fontFamily
                        font.pixelSize: 15
                    }

                    TextField {
                        id: input
                        anchors.fill: parent
                        anchors.leftMargin: 14
                        anchors.rightMargin: 14
                        opacity: (App.chat.recording || root.voiceFinger) ? 0 : 1
                        Behavior on opacity { NumberAnimation { duration: Theme.anim(160); easing.type: Easing.OutCubic } }
                        placeholderText: ""
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: 15
                        verticalAlignment: TextInput.AlignVCenter
                        leftPadding: 0
                        rightPadding: 0
                        topPadding: 0
                        bottomPadding: 0
                        background: Item {}
                        enabled: !App.chat.recording && !root.voiceFinger
                        Keys.onReturnPressed: root.send()
                        onTextChanged: {
                            const typingOn = App.prefs.getBool("typing") !== false
                            if (text.trim().length > 0 && !App.chat.activeIsFavorites && typingOn) {
                                root.selfTyping = true
                                App.chat.setTyping(true)
                                typingOff.restart()
                            } else {
                                root.selfTyping = false
                                App.chat.setTyping(false)
                            }
                        }
                    }

                    Item {
                        id: recPanel
                        anchors.fill: parent
                        anchors.leftMargin: 12
                        anchors.rightMargin: 10
                        opacity: (App.chat.recording || root.voiceFinger) ? 1 : 0
                        visible: opacity > 0
                        Behavior on opacity { NumberAnimation { duration: Theme.anim(180); easing.type: Easing.OutCubic } }
                        property var trail: [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]

                        Timer {
                            interval: 90
                            running: App.chat.recording
                            repeat: true
                            onTriggered: {
                                const next = recPanel.trail.slice(1)
                                next.push(App.chat.voiceLevel)
                                recPanel.trail = next
                            }
                        }

                        AccentGlyph {
                            id: recDot
                            width: 16
                            height: 16
                            anchors.verticalCenter: parent.verticalCenter
                            name: "mic"
                            tint: Theme.danger
                            scale: App.chat.recording ? (0.86 + App.chat.voiceLevel * 0.28) : 1
                            Behavior on scale { NumberAnimation { duration: Theme.anim(90); easing.type: Easing.OutCubic } }
                        }

                        Text {
                            id: recClock
                            anchors.left: recDot.right
                            anchors.leftMargin: 8
                            anchors.verticalCenter: parent.verticalCenter
                            text: root.clipClock(App.chat.voiceMs)
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                            font.weight: Font.DemiBold
                        }

                        AccentGlyph {
                            visible: root.voiceLocked
                            anchors.left: recClock.right
                            anchors.leftMargin: 8
                            anchors.verticalCenter: parent.verticalCenter
                            width: 16
                            height: 16
                            name: "lock"
                            tint: Theme.primary
                        }

                        Row {
                            id: cancelHint
                            visible: !root.voiceLocked
                            anchors.right: parent.right
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 6
                            transform: Translate {
                                x: root.voiceFinger ? Math.max(-96, Math.min(0, root.voiceDx)) : 0
                                Behavior on x {
                                    enabled: !root.voiceFinger
                                    NumberAnimation { duration: Theme.anim(180); easing.type: Easing.OutCubic }
                                }
                            }
                            AccentGlyph {
                                anchors.verticalCenter: parent.verticalCenter
                                width: 16
                                height: 16
                                name: root.voiceDx < -36 ? "close" : "arrow-left"
                                tint: root.voiceDx < -36 ? Theme.danger : Theme.muted
                            }
                            Text {
                                anchors.verticalCenter: parent.verticalCenter
                                text: root.voiceDx < -36 ? "Отпустите — отмена" : "Отмена"
                                color: root.voiceDx < -36 ? Theme.danger : Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: 13
                                font.weight: Font.DemiBold
                            }
                        }

                        Row {
                            visible: root.voiceLocked
                            anchors.left: recClock.right
                            anchors.leftMargin: 32
                            anchors.right: parent.right
                            anchors.verticalCenter: parent.verticalCenter
                            height: 22
                            spacing: 2
                            Repeater {
                                model: recPanel.trail
                                delegate: Item {
                                    required property var modelData
                                    width: 3
                                    height: 22
                                    Rectangle {
                                        anchors.horizontalCenter: parent.horizontalCenter
                                        anchors.bottom: parent.bottom
                                        width: 3
                                        radius: 1.5
                                        height: 4 + Number(modelData) * 18
                                        color: Theme.danger
                                        Behavior on height { NumberAnimation { duration: Theme.anim(90); easing.type: Easing.OutCubic } }
                                    }
                                }
                            }
                        }
                    }
                }

                Item {
                    z: 6
                    visible: (App.chat.recording || root.voiceFinger) && !root.voiceLocked
                    anchors.horizontalCenter: actionSlot.horizontalCenter
                    anchors.bottom: actionSlot.top
                    anchors.bottomMargin: 8
                    width: 44
                    height: 92
                    transform: Translate {
                        y: root.voiceFinger ? Math.max(-36, Math.min(0, root.voiceDy)) : 0
                        Behavior on y {
                            enabled: !root.voiceFinger
                            NumberAnimation { duration: Theme.anim(200); easing.type: Easing.OutCubic }
                        }
                    }

                    Rectangle {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.top: parent.top
                        width: 36
                        height: 36
                        radius: 18
                        color: Theme.card
                        border.width: 1
                        border.color: Theme.stroke
                        scale: 0.92 + Math.min(1, Math.max(0, -root.voiceDy) / 72) * 0.18
                        AccentGlyph {
                            anchors.centerIn: parent
                            width: 18
                            height: 18
                            name: "lock"
                            tint: -root.voiceDy > 48 ? Theme.primary : Theme.muted
                        }
                    }

                    AccentGlyph {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: 4
                        width: 18
                        height: 18
                        name: "arrow-up"
                        tint: Theme.muted
                        SequentialAnimation on anchors.bottomMargin {
                            running: App.chat.recording && !root.voiceLocked && !root.voiceFinger
                            loops: Animation.Infinite
                            NumberAnimation { to: 12; duration: Theme.anim(500); easing.type: Easing.InOutCubic }
                            NumberAnimation { to: 4; duration: Theme.anim(500); easing.type: Easing.InOutCubic }
                        }
                    }
                }
            }
        }
    }

    } // scene

    Item {
        id: liftLayer
        anchors.fill: parent
        visible: liftLayer.lifting
        z: 40
        property bool lifting: false

        property real holeX: 0
        property real holeY: 0
        property real holeW: 1
        property real holeH: 1
        readonly property real holeR: 20

        ShaderEffectSource {
            id: sceneGrab
            anchors.fill: parent
            sourceItem: scene
            live: liftLayer.visible
            hideSource: false
            smooth: true
            visible: false
        }

        Canvas {
            id: blurMask
            anchors.fill: parent
            visible: true
            opacity: 0.01
            z: -1
            enabled: false
            onPaint: {
                const ctx = getContext("2d")
                ctx.reset()
                const w = width
                const h = height
                ctx.clearRect(0, 0, w, h)
                ctx.fillStyle = "white"
                ctx.fillRect(0, 0, w, h)
                ctx.globalCompositeOperation = "destination-out"
                const x = liftLayer.holeX - 6
                const y = liftLayer.holeY - 6
                const rw = liftLayer.holeW + 12
                const rh = liftLayer.holeH + 12
                const r = Math.min(liftLayer.holeR, rw / 2, rh / 2)
                ctx.beginPath()
                ctx.moveTo(x + r, y)
                ctx.lineTo(x + rw - r, y)
                ctx.quadraticCurveTo(x + rw, y, x + rw, y + r)
                ctx.lineTo(x + rw, y + rh - r)
                ctx.quadraticCurveTo(x + rw, y + rh, x + rw - r, y + rh)
                ctx.lineTo(x + r, y + rh)
                ctx.quadraticCurveTo(x, y + rh, x, y + rh - r)
                ctx.lineTo(x, y + r)
                ctx.quadraticCurveTo(x, y, x + r, y)
                ctx.closePath()
                ctx.fill()
            }
            onWidthChanged: requestPaint()
            onHeightChanged: requestPaint()
        }

        ShaderEffectSource {
            id: maskGrab
            anchors.fill: parent
            sourceItem: blurMask
            live: liftLayer.visible
            hideSource: false
            smooth: true
            visible: false
        }

        MultiEffect {
            anchors.fill: parent
            source: sceneGrab
            blurEnabled: true
            blur: 0.8
            blurMax: 32
            saturation: 1.0
            autoPaddingEnabled: false
            maskEnabled: true
            maskSource: maskGrab
            maskThresholdMin: 0.5
            maskSpreadAtMin: 1.0
        }

        MouseArea {
            anchors.fill: parent
            onClicked: msgMenu.close()
        }
    }

    component MsgAction: Rectangle {
        property string label: ""
        property string iconName: ""
        property color labelColor: Theme.ink
        property color glyphColor: Theme.primary
        property color pressColor: Theme.primarySoft
        signal triggered()
        width: menuCol.width
        height: 48
        radius: 12
        color: hit.pressed ? pressColor : "transparent"
        Row {
            anchors.fill: parent
            anchors.leftMargin: 10
            anchors.rightMargin: 12
            spacing: 10
            AccentGlyph {
                width: 22
                height: 22
                anchors.verticalCenter: parent.verticalCenter
                name: iconName
                tint: glyphColor
            }
            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: label
                color: labelColor
                font.family: Theme.fontFamily
                font.pixelSize: 16
            }
        }
        MouseArea {
            id: hit
            anchors.fill: parent
            onClicked: parent.triggered()
        }
    }

    AppPopup {
        id: msgMenu
        z: 55
        padding: 6
        modal: true
        dim: false
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        transformOrigin: Item.TopLeft
        width: 232
        onClosed: liftLayer.lifting = false
        property int msgId: 0
        property string msgBody: ""
        property bool msgMine: false
        property string msgKind: ""
        readonly property bool canCopy: {
            const b = msgBody.trim()
            if (!b.length || b === "Фото" || b === "Музыка")
                return false
            return msgKind !== "voice"
        }
        readonly property bool canEdit: msgMine
                                         && msgKind !== "voice" && msgKind !== "audio"
                                         && msgKind !== "call" && msgKind !== "video_call"
                                         && msgKind !== "file"
        readonly property int rowCount: 1 + (canCopy ? 1 : 0) + (canEdit ? 1 : 0) + (msgMine ? 1 : 0)
        height: rowCount * 48 + 58

        background: Item {
            Rectangle {
                anchors.fill: parent
                anchors.topMargin: 4
                radius: 18
                color: Theme.shadowSoft
                opacity: Theme.dark ? 0.4 : 1
            }
            Rectangle {
                anchors.fill: parent
                radius: 18
                color: Theme.card
                border.width: 1
                border.color: Theme.dark ? Theme.stroke : "#EDE8E0"
                antialiasing: true
            }
        }

        Column {
            id: menuCol
            anchors.fill: parent
            spacing: 0
            Flickable {
                width: parent.width
                height: 46
                contentWidth: emojiRow.width
                contentHeight: height
                clip: true
                flickableDirection: Flickable.HorizontalFlick
                boundsBehavior: Flickable.StopAtBounds
                Row {
                    id: emojiRow
                    height: 46
                    spacing: 2
                    Repeater {
                        model: App.chat.reactionChoices()
                        delegate: Item {
                            required property string modelData
                            width: 40
                            height: 46
                            Rectangle {
                                anchors.centerIn: parent
                                width: 36
                                height: 36
                                radius: 18
                                color: (root.likeRev >= 0 && App.chat.myReaction(msgMenu.msgId) === modelData)
                                       ? Theme.primarySoft : "transparent"
                            }
                            Text {
                                anchors.centerIn: parent
                                text: modelData
                                font.family: "Segoe UI Emoji"
                                font.pixelSize: 22
                                font.italic: false
                            }
                            MouseArea {
                                anchors.fill: parent
                                onClicked: {
                                    App.chat.setMessageReaction(msgMenu.msgId, modelData)
                                    msgMenu.close()
                                }
                            }
                        }
                    }
                }
            }
            MsgAction {
                label: "Ответить"
                iconName: "reply"
                onTriggered: {
                    msgMenu.close()
                    App.chat.setReplyTo(msgMenu.msgId, msgMenu.msgBody)
                }
            }
            MsgAction {
                visible: msgMenu.canCopy
                height: visible ? 48 : 0
                label: "Копировать"
                iconName: "copy"
                onTriggered: {
                    msgMenu.close()
                    App.copyText(msgMenu.msgBody)
                }
            }
            MsgAction {
                visible: msgMenu.canEdit
                height: visible ? 48 : 0
                label: "Изменить"
                iconName: "edit"
                onTriggered: {
                    msgMenu.close()
                    App.chat.setEditing(msgMenu.msgId, msgMenu.msgBody)
                    input.text = msgMenu.msgBody
                    input.forceActiveFocus()
                }
            }
            MsgAction {
                visible: msgMenu.msgMine
                height: visible ? 48 : 0
                label: "Удалить"
                iconName: "trash"
                labelColor: Theme.danger
                glyphColor: Theme.danger
                pressColor: Theme.dark ? "#3A2428" : "#FDECEC"
                onTriggered: {
                    msgMenu.close()
                    App.chat.deleteMessage(msgMenu.msgId)
                }
            }
        }
    }

    function openMsgMenu(bubbleItem, id, body, mine, kind) {
        root.heldBubble = bubbleItem
        msgMenu.msgId = id
        msgMenu.msgBody = body || ""
        msgMenu.msgMine = !!mine
        msgMenu.msgKind = kind || ""
        const hole = bubbleItem.mapToItem(liftLayer, 0, 0)
        liftLayer.holeX = hole.x
        liftLayer.holeY = hole.y
        liftLayer.holeW = bubbleItem.width
        liftLayer.holeH = bubbleItem.height
        liftLayer.lifting = true
        const host = msgMenu.parent || root
        const at = bubbleItem.mapToItem(host, 0, 0)
        const w = msgMenu.width
        const h = msgMenu.height
        let x = mine ? (at.x + bubbleItem.width - w) : at.x
        let y = at.y + bubbleItem.height + 12
        if (x + w > host.width - 10)
            x = host.width - w - 10
        if (x < 10)
            x = 10
        if (y + h > host.height - 10)
            y = Math.max(10, at.y - h - 12)
        if (y < 10)
            y = 10
        msgMenu.x = x
        msgMenu.y = y
        Qt.callLater(function () {
            blurMask.requestPaint()
            msgMenu.open()
        })
    }

    function clipClock(ms) {
        const s = Math.max(0, Math.round(Number(ms) / 1000))
        return Math.floor(s / 60) + ":" + String(s % 60).padStart(2, "0")
    }

    function revealLatest() {
        if (!stickToEnd || !messageList)
            return
        Qt.callLater(function () {
            if (messageList)
                messageList.positionViewAtEnd()
        })
    }

    function send() {
        if (root.pendingPhoto.length > 0 && App.chat.editingMessageId <= 0) {
            const cap = String(input.text || "").trim()
            if (App.chat.sendAttachment(root.pendingPhoto, cap)) {
                root.pendingPhoto = ""
                input.text = ""
                App.chat.setTyping(false)
                root.stickToEnd = true
                root.revealLatest()
            }
            return
        }
        const t = input.text
        if (!t || !String(t).trim().length)
            return
        if (App.chat.sendMessage(String(t))) {
            input.text = ""
            App.chat.setTyping(false)
            root.stickToEnd = true
            root.revealLatest()
        }
    }

    MediaSheet {
        id: mediaSheet
        anchors.fill: parent
        z: 50
        onPhotoChosen: (url) => {
            if (App.chat.editingMessageId > 0)
                App.chat.clearCompose()
            root.pendingPhoto = url
            input.forceActiveFocus()
        }
        onAlbumReady: (urls, caption) => {
            if (App.chat.editingMessageId > 0)
                App.chat.clearCompose()
            if (App.chat.sendAlbum(urls, caption)) {
                root.stickToEnd = true
                root.revealLatest()
            }
        }
        onSendFile: (url) => {
            if (App.chat.sendAttachment(url, ""))
                messageList.positionViewAtEnd()
        }
    }

    Connections {
        target: App.gallery
        function onShotReady(url) {
            if (!mediaSheet.shown)
                return
            mediaSheet.togglePick(url)
        }
    }

    Item {
        visible: root.viewerPath.length > 0 || root.viewerReveal > 0.02
        opacity: root.viewerReveal
        anchors.fill: parent
        z: 80

        Rectangle {
            anchors.fill: parent
            color: "#E6101014"
            MouseArea { anchors.fill: parent; onClicked: root.closeViewer() }
        }

        AccentGlyph {
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.rightMargin: 18
            anchors.topMargin: 18
            width: 22
            height: 22
            name: "close"
            tint: "#FFFFFF"
            z: 2
            MouseArea {
                anchors.fill: parent
                anchors.margins: -10
                cursorShape: Qt.PointingHandCursor
                onClicked: root.closeViewer()
            }
        }

        Image {
            visible: root.viewerKind === "image"
            anchors.fill: parent
            anchors.margins: 48
            fillMode: Image.PreserveAspectFit
            asynchronous: true
            source: visible ? root.localFileUrl(root.viewerPath) : ""
        }

        VideoStage {
            id: videoStage
            visible: root.viewerKind === "video"
            anchors.fill: parent
            anchors.margins: 48
            source: App.chat
        }

        Text {
            visible: root.viewerKind === "video" && !videoStage.hasFrame
            anchors.centerIn: parent
            width: Math.min(360, parent.width - 80)
            horizontalAlignment: Text.AlignHCenter
            text: App.chat.lastError.length > 0 ? App.chat.lastError : "Видео открывается в RaiseHand"
            color: "white"
            font.family: Theme.fontFamily
            font.pixelSize: 16
            wrapMode: Text.Wrap
        }

        Item {
            visible: root.viewerKind === "video"
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 28
            width: 56
            height: 56
            z: 2
            Rectangle {
                anchors.fill: parent
                radius: 28
                color: "#F2FFFFFF"
            }
            AccentGlyph {
                anchors.centerIn: parent
                width: 22
                height: 22
                name: App.chat.playing ? "pause" : "play"
                tint: Theme.ink
            }
            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: App.chat.togglePlay(root.viewerPath)
            }
        }

        Rectangle {
            visible: root.viewerKind !== "image" && root.viewerKind !== "video"
            anchors.centerIn: parent
            width: Math.min(420, parent.width - 80)
            height: fileCard.implicitHeight + 48
            radius: 24
            color: Theme.card
            Column {
                id: fileCard
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.margins: 24
                spacing: 8
                Text {
                    width: parent.width
                    text: root.viewerName()
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 18
                    font.weight: Font.DemiBold
                    wrapMode: Text.Wrap
                }
                Text {
                    width: parent.width
                    text: root.viewerKind === "audio" ? "Аудио играет в RaiseHand"
                          : (root.viewerKind === "video" ? "Видео играет в RaiseHand" : "Файл открыт в RaiseHand")
                    color: Theme.muted
                    font.family: Theme.fontFamily
                    font.pixelSize: 14
                    wrapMode: Text.Wrap
                }
            }
        }
    }
}
