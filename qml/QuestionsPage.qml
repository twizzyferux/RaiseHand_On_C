import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal backRequested()

    property var items: []
    property string notice: ""
    property int answerId: 0
    property bool answering: false

    function reload() {
        items = App.chat.listQuestions()
    }
    function submitAsk() {
        const text = askField.text.trim()
        if (!text.length) {
            notice = "Напишите вопрос"
            return
        }
        if (App.chat.addQuestion(text)) {
            askField.text = ""
            notice = App.chat.lastNotice || ""
            reload()
        } else {
            notice = App.chat.lastError.length ? App.chat.lastError : "Не удалось добавить вопрос"
        }
    }
    function answerText() {
        return PcBuild ? pcAnswer.text : answerField.text
    }
    function beginAnswer(id, text) {
        root.answerId = id
        answerField.text = text
        pcAnswer.text = text
        if (PcBuild)
            root.answering = true
        else
            answerDialog.open()
    }
    function saveAnswer() {
        const text = root.answerText().trim()
        if (text.length === 0 || root.answerId <= 0)
            return
        if (App.chat.answerQuestion(root.answerId, text)) {
            answerField.text = ""
            pcAnswer.text = ""
            root.answering = false
            answerDialog.close()
            root.notice = App.chat.lastNotice || ""
            root.reload()
        } else if (App.chat.lastError.length > 0) {
            root.notice = App.chat.lastError
        }
    }
    Component.onCompleted: reload()
    Connections {
        target: App.chat
        function onQuestionsChanged() { root.reload() }
    }

    Rectangle { anchors.fill: parent; color: Theme.bg }

    Column {
        id: askBar
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 16
        spacing: 8

        PillField {
            id: pcAnswer
            visible: root.answering
            width: parent.width
            height: visible ? 44 : 0
            placeholderText: "Короткий ответ"
            onAccepted: root.saveAnswer()
        }
        Row {
            visible: root.answering
            width: parent.width
            height: visible ? 40 : 0
            spacing: 8
            Rectangle {
                width: (parent.width - 8) / 2
                height: 40
                radius: 12
                color: Theme.fieldBg
                Text {
                    anchors.centerIn: parent
                    text: "Отмена"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 14
                    font.weight: Font.DemiBold
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        root.answering = false
                        pcAnswer.text = ""
                    }
                }
            }
            Rectangle {
                width: (parent.width - 8) / 2
                height: 40
                radius: 12
                color: pcAnswer.text.trim().length > 0 ? Theme.primary : Theme.primarySoft
                Text {
                    anchors.centerIn: parent
                    text: "Сохранить"
                    color: Theme.primaryText
                    font.family: Theme.fontFamily
                    font.pixelSize: 14
                    font.weight: Font.DemiBold
                }
                MouseArea { anchors.fill: parent; onClicked: root.saveAnswer() }
            }
        }
        PillField {
            id: askField
            visible: !root.answering
            width: parent.width
            height: visible ? 44 : 0
            placeholderText: "Напишите вопрос"
            onAccepted: root.submitAsk()
        }
        Rectangle {
            visible: !root.answering
            width: parent.width
            height: visible ? 40 : 0
            radius: 12
            color: askField.text.trim().length > 0 ? Theme.primary : Theme.primarySoft
            Text {
                anchors.centerIn: parent
                text: "Добавить вопрос"
                color: Theme.primaryText
                font.family: Theme.fontFamily
                font.pixelSize: 15
                font.weight: Font.DemiBold
                font.italic: false
            }
            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: root.submitAsk()
            }
        }
    }

    ColumnLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: askBar.top
        anchors.leftMargin: Theme.pagePadding
        anchors.rightMargin: Theme.pagePadding
        anchors.topMargin: Theme.pagePadding
        anchors.bottomMargin: 8
        spacing: 12

        PageHeader {
            visible: !PcBuild
            Layout.fillWidth: true
            Layout.preferredHeight: visible ? implicitHeight : 0
            title: "Вопросы"
            subtitle: App.chat.activePeerName
            onBackRequested: root.backRequested()
        }

        Item {
            visible: PcBuild
            Layout.fillWidth: true
            Layout.preferredHeight: visible ? 52 : 0
            Text {
                anchors.centerIn: parent
                text: "Вопросы"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 16
                font.weight: Font.DemiBold
                font.italic: false
            }
            AccentGlyph {
                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter
                width: 18
                height: 18
                name: "back"
                tint: Theme.muted
                MouseArea {
                    anchors.fill: parent
                    anchors.margins: -10
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.backRequested()
                }
            }
        }

        Text {
            Layout.fillWidth: true
            visible: root.notice.length > 0
            text: root.notice
            color: Theme.primary
            font.family: Theme.fontFamily
            font.pixelSize: 14
            wrapMode: Text.WordWrap
        }

        Text {
            Layout.fillWidth: true
            visible: root.items.length === 0
            text: "Вопросов пока нет. Новый вопрос останется на этом компьютере."
            color: Theme.muted
            font.family: Theme.fontFamily
            font.pixelSize: 15
            wrapMode: Text.WordWrap
        }

        AppList {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 10
            model: root.items
            delegate: SoftCard {
                width: ListView.view.width
                height: qCol.implicitHeight + 28
                required property int index
                required property var modelData
                Column {
                    id: qCol
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.margins: 16
                    spacing: 8
                    Item {
                        width: parent.width
                        height: Math.max(28, qText.implicitHeight)
                        Rectangle {
                            width: 28; height: 28; radius: 10
                            color: Theme.primarySoft
                            Text {
                                anchors.centerIn: parent
                                text: "#" + (index + 1)
                                color: Theme.primary
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                                font.bold: true
                            }
                        }
                        Text {
                            id: qText
                            x: 36
                            width: parent.width - 36 - likeBox.width - 10
                            text: modelData.body
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 15
                            wrapMode: Text.WordWrap
                        }
                        Row {
                            id: likeBox
                            anchors.right: parent.right
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 4
                            LikeMark {
                                tint: modelData.liked ? Theme.primary : Theme.muted
                                filled: !!modelData.liked
                            }
                            Text {
                                text: String(modelData.likes)
                                color: modelData.liked ? Theme.primary : Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: 14
                                font.weight: Font.DemiBold
                            }
                        }
                        HitArea {
                            x: likeBox.x - 8
                            y: likeBox.y - 8
                            width: likeBox.width + 16
                            height: likeBox.height + 16
                            onClicked: {
                                App.chat.toggleQuestionLike(modelData.id)
                                root.reload()
                            }
                        }
                    }
                    Row {
                        spacing: 12
                        Text {
                            visible: modelData.answered
                            text: "Есть ответ"
                            color: Theme.teacherTagText
                            font.family: Theme.fontFamily
                            font.pixelSize: 12
                            font.bold: true
                        }
                    }
                    Text {
                        visible: modelData.answered
                        width: parent.width
                        text: (modelData.answerBy || "Учитель") + ": " + modelData.answer
                        color: Theme.muted
                        font.family: Theme.fontFamily
                        font.pixelSize: 13
                        wrapMode: Text.WordWrap
                    }
                    Item {
                        visible: App.session.role === "teacher"
                        width: parent.width
                        height: 32
                        Text {
                            anchors.left: parent.left
                            anchors.verticalCenter: parent.verticalCenter
                            text: modelData.answered ? "Изменить ответ" : "Ответить"
                            color: Theme.primary
                            font.family: Theme.fontFamily
                            font.pixelSize: 14
                            font.weight: Font.DemiBold
                        }
                        HitArea {
                            anchors.fill: parent
                            onClicked: root.beginAnswer(modelData.id, modelData.answered ? (modelData.answer || "") : "")
                        }
                    }
                }
            }
        }

    }

    AppPopup {
        id: answerDialog
        parent: Overlay.overlay
        anchors.centerIn: Overlay.overlay
        width: Math.min(root.width - 40, 360)
        height: answerCol.implicitHeight + 32
        modal: true
        dim: false
        focus: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        background: Rectangle {
            radius: 18
            color: Theme.card
            border.color: Theme.stroke
            border.width: 1
        }
        onOpened: answerField.forceActiveFocus()
        Column {
            id: answerCol
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 16
            spacing: 12
            Text {
                width: parent.width
                text: "Ответ учителя"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 18
                font.weight: Font.DemiBold
            }
            PillField {
                id: answerField
                width: parent.width
                height: 48
                placeholderText: "Короткий ответ"
                onAccepted: root.saveAnswer()
            }
            Text {
                width: parent.width
                text: "Ответ останется на этом компьютере."
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 13
                wrapMode: Text.WordWrap
            }
            Row {
                width: parent.width
                spacing: 8
                Rectangle {
                    width: (parent.width - 8) / 2
                    height: 44
                    radius: 14
                    color: Theme.fieldBg
                    Text {
                        anchors.centerIn: parent
                        text: "Отмена"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: 15
                        font.weight: Font.DemiBold
                    }
                    MouseArea { anchors.fill: parent; onClicked: answerDialog.close() }
                }
                Rectangle {
                    width: (parent.width - 8) / 2
                    height: 44
                    radius: 14
                    color: answerField.text.trim().length > 0 ? Theme.primary : Theme.primarySoft
                    Text {
                        anchors.centerIn: parent
                        text: "Сохранить"
                        color: Theme.primaryText
                        font.family: Theme.fontFamily
                        font.pixelSize: 15
                        font.weight: Font.DemiBold
                    }
                    MouseArea { anchors.fill: parent; onClicked: root.saveAnswer() }
                }
            }
        }
    }
}
