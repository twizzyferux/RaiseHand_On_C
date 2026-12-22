import QtQuick
import QtQuick.Controls
import QtQuick.Window
import RaiseHand

ApplicationWindow {
    id: root
    width: PcBuild ? 1180 : Theme.phoneWidth
    height: PcBuild ? 780 : Theme.phoneHeight
    minimumWidth: PcBuild ? 960 : 360
    minimumHeight: PcBuild ? 680 : 640
    visible: true
    visibility: Qt.platform.os === "android" ? Window.FullScreen : Window.AutomaticVisibility
    title: "RaiseHand"
    color: Theme.bg
    font.family: Theme.fontFamily
    font.styleName: "Regular"
    font.italic: false
    font.bold: false
    font.weight: Font.Normal

    // Кастомная title bar только на Windows PC
    readonly property bool customTitleBar: PcBuild && Qt.platform.os === "windows"
    flags: customTitleBar ? (Qt.Window | Qt.FramelessWindowHint) : Qt.Window

    CustomTitleBar {
        id: titleBar
        visible: root.customTitleBar
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        window: root
        z: 50
    }

    AppStack {
        id: stack
        anchors.top: titleBar.visible ? titleBar.bottom : parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        slide: !PcBuild
        initialItem: welcomePage
    }

    // Ресайз-ручки по краям (только когда окно не maximized и есть кастомный бар)
    Repeater {
        model: root.customTitleBar && root.visibility !== Window.Maximized ? [
            { edge: Qt.LeftEdge, x: 0, y: 8, w: 6, h: root.height - 16 },
            { edge: Qt.RightEdge, x: root.width - 6, y: 8, w: 6, h: root.height - 16 },
            { edge: Qt.TopEdge, x: 8, y: 0, w: root.width - 16, h: 6 },
            { edge: Qt.BottomEdge, x: 8, y: root.height - 6, w: root.width - 16, h: 6 },
            { edge: Qt.TopLeftCorner, x: 0, y: 0, w: 10, h: 10 },
            { edge: Qt.TopRightCorner, x: root.width - 10, y: 0, w: 10, h: 10 },
            { edge: Qt.BottomLeftCorner, x: 0, y: root.height - 10, w: 10, h: 10 },
            { edge: Qt.BottomRightCorner, x: root.width - 10, y: root.height - 10, w: 10, h: 10 }
        ] : []

        MouseArea {
            x: modelData.x
            y: modelData.y
            width: modelData.w
            height: modelData.h
            z: 55
            acceptedButtons: Qt.LeftButton
            cursorShape: {
                const e = modelData.edge
                if (e === Qt.LeftEdge || e === Qt.RightEdge) return Qt.SizeHorCursor
                if (e === Qt.TopEdge || e === Qt.BottomEdge) return Qt.SizeVerCursor
                if (e === Qt.TopLeftCorner || e === Qt.BottomRightCorner) return Qt.SizeFDiagCursor
                return Qt.SizeBDiagCursor
            }
            onPressed: root.startSystemResize(modelData.edge)
        }
    }

    Rectangle {
        id: boot
        anchors.fill: parent
        z: 80
        color: Theme.bg
        visible: opacity > 0.01
        opacity: root.booting ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: Theme.anim(180); easing.type: Easing.OutCubic } }
        Column {
            anchors.centerIn: parent
            spacing: 10
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "RaiseHand"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 28
                font.weight: Font.DemiBold
            }
            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Загрузка чатов"
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 15
            }
        }
    }

    property bool booting: true

    EdgeBack { stack: stack }

    CallScreen {
        anchors.fill: parent
        z: 60
        visible: App.call.state !== "idle"
    }

    function syncChrome() {
        let kb = 0
        if (Qt.inputMethod.visible) {
            const r = Qt.inputMethod.keyboardRectangle
            kb = Math.max(0, Math.round(root.height - r.y))
        }
        Theme.keyboardInset = kb
        const android = Qt.platform.os === "android"
        Theme.safeTop = android ? 32 : 12
        Theme.homePad = kb > 0 ? kb : (android ? 48 : 28)
    }

    function goBack() {
        if (App.call.state !== "idle") {
            App.call.hangup()
            return
        }
        const top = stack.currentItem
        if (top && top.dismiss && top.dismiss())
            return
        if (stack.depth > 1) {
            stack.pop()
            return
        }
        if (Qt.platform.os === "android")
            Qt.quit()
    }

    Keys.onPressed: (event) => {
        if (event.key === Qt.Key_Back) {
            event.accepted = true
        }
    }
    Keys.onReleased: (event) => {
        if (event.key === Qt.Key_Back) {
            event.accepted = true
            goBack()
        }
    }

    Shortcut {
        sequences: [StandardKey.Back]
        context: Qt.ApplicationShortcut
        onActivated: root.goBack()
    }

    Connections {
        target: Qt.inputMethod
        function onVisibleChanged() { root.syncChrome() }
        function onKeyboardRectangleChanged() { root.syncChrome() }
    }

    Component.onCompleted: {
        if (App.fontFamily && App.fontFamily.length)
            Theme.fontFamily = App.fontFamily
        Theme.bindPrefs(App.prefs)
        I18n.bindPrefs(App.prefs)
        App.applyPresentation()
        root.syncChrome()
        Qt.callLater(root.finishBoot)
    }

    function finishBoot() {
        if (App.auth.restoreSession()) {
            App.chat.refreshChats()
            App.chat.refreshGroups()
            stack.replace(homePage)
        }
        root.booting = false
        App.startSync()
        if (root.contentItem)
            root.contentItem.forceActiveFocus()
    }

    // окно сразу следует Theme.bg при смене светлой/тёмной темы
    Binding on color { value: Theme.bg }

    Component {
        id: welcomePage
        Welcome {
            onLoginRequested: stack.replace(loginPage)
            onStudentRequested: {
                App.auth.draftRole = "student"
                stack.replace(regFlowPage)
            }
            onTeacherRequested: {
                App.auth.draftRole = "teacher"
                stack.replace(regFlowPage)
            }
        }
    }

    Component {
        id: loginPage
        Login {
            onLoggedIn: {
                App.chat.refreshChats()
                App.chat.refreshGroups()
                stack.replace(homePage)
            }
            onBackRequested: stack.replace(welcomePage)
        }
    }

    Component {
        id: regFlowPage
        RegFlow {
            onBackRequested: stack.replace(welcomePage)
            onFinished: {
                App.chat.refreshChats()
                App.chat.refreshGroups()
                stack.replace(homePage)
            }
        }
    }

    Component {
        id: homePage
        Home {
            onOpenChat: (peerId, title) => {
                // groups уже вызывают openGroup; DM — openChat
                if (!App.chat.activeIsGroup || App.chat.activeGroupId !== peerId)
                    App.chat.openChat(peerId, title)
                if (!PcBuild)
                    stack.push(chatViewPage)
            }
            onOpenProfile: {
                if (App.chat.activeIsGroup)
                    stack.push(groupProfilePage)
                else
                    stack.push(contactProfilePage)
            }
            onOpenQuestions: stack.push(questionsPage)
            onNewChatRequested: (mode) => stack.push(newChatPage, { mode: mode || "chat" })
            onLogoutRequested: {
                App.logEvent("LOGOUT user=" + (App.session.publicId || ""))
                App.chat.closeChat()
                App.auth.logout()
                stack.replace(welcomePage)
            }
            onBackToWelcome: {
                App.chat.closeChat()
                App.auth.logout()
                stack.replace(welcomePage)
            }
        }
    }

    Component {
        id: newChatPage
        NewChatPage {
            onBackRequested: stack.pop()
            onOpenChat: (peerId, title) => {
                App.chat.openChat(peerId, title)
                if (PcBuild)
                    stack.pop()
                else
                    stack.replace(chatViewPage)
            }
            onOpenGroup: (groupId, title) => {
                App.chat.openGroup(groupId, title)
                if (PcBuild)
                    stack.pop()
                else
                    stack.replace(chatViewPage)
            }
        }
    }

    Component {
        id: chatViewPage
        ChatView {
            // данные чата живут до конца анимации ухода, иначе на секунду
            // пропадают имя, сообщения и вместо аватара вспыхивает «?»
            property bool leaving: false

            Component.onCompleted: {
                App.chat.setThreadVisible(StackView.status === StackView.Active)
            }

            StackView.onStatusChanged: {
                App.chat.setThreadVisible(StackView.status === StackView.Active)
            }

            StackView.onRemoved: {
                App.chat.setThreadVisible(false)
                if (leaving)
                    App.chat.closeChat()
            }
            onBackRequested: {
                leaving = true
                App.chat.refreshChats()
                App.chat.refreshGroups()
                stack.pop()
            }
            onProfileRequested: {
                if (App.chat.activeIsGroup)
                    stack.push(groupProfilePage)
                else
                    stack.push(contactProfilePage)
            }
            onQuestionsRequested: stack.push(questionsPage)
        }
    }

    Component {
        id: contactProfilePage
        ContactProfile {
            onBackRequested: stack.pop()
            onOpenChatRequested: stack.pop()
        }
    }

    Component {
        id: groupProfilePage
        GroupProfile {
            onBackRequested: stack.pop()
            onQuestionsRequested: stack.push(questionsPage)
        }
    }

    Component {
        id: questionsPage
        QuestionsPage {
            onBackRequested: stack.pop()
        }
    }
}
