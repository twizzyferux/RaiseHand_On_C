import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal backRequested()
    signal privacyRequested()
    signal avatarRequested()

    property string note: ""
    property bool noteError: false

    function load() {
        const p = App.auth.myProfile()
        firstField.text = p.firstName || ""
        lastField.text = p.lastName || ""
        nickField.text = p.nickname || ""
        contactField.text = p.contact || ""
        aboutField.text = p.status || ""
    }

    function save() {
        const ok = App.auth.updateMyProfile(
            firstField.text, lastField.text, nickField.text,
            contactField.text, aboutField.text)
        noteError = !ok
        note = ok ? (App.auth.infoMessage || "Профиль обновлён")
                  : (App.auth.lastError || "Не удалось сохранить")
    }

    Component.onCompleted: load()
    onVisibleChanged: if (visible) load()
    Connections {
        target: App.session
        function onChanged() {
            if (firstField.activeFocus || lastField.activeFocus || nickField.activeFocus
                    || contactField.activeFocus || aboutField.activeFocus)
                return
            root.load()
        }
    }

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
        title: I18n.t("profile")
        onBackRequested: root.backRequested()
    }

    Flickable {
        id: flick
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: header.bottom
        anchors.bottom: parent.bottom
        contentWidth: width
        contentHeight: col.implicitHeight + 24
        clip: true

        Column {
            id: col
            width: flick.width
            leftPadding: 16
            rightPadding: 16
            topPadding: 16
            bottomPadding: 24
            spacing: 14

            Item {
                width: col.width - 32
                height: PcBuild ? 112 : (avatarHint.visible ? avatarHint.y + avatarHint.height : seenLine.y + seenLine.height)

                Row {
                    visible: PcBuild
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 18
                    AvatarCircle {
                        seed: App.prefs.getBool("hide_avatar") ? 0 : App.session.userId
                        label: App.prefs.getBool("hide_avatar") ? "?" : App.session.displayName
                        imageSource: App.prefs.getBool("hide_avatar") ? "" : App.auth.myAvatarUrl
                        size: 96
                        MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: root.avatarRequested() }
                    }
                    Column {
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 2
                        Text {
                            text: App.session.displayName
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 22
                            font.weight: Font.DemiBold
                        }
                        Text {
                            text: App.session.nickname.length ? ("@" + App.session.nickname) : "ник не задан"
                            color: Theme.muted
                            font.family: Theme.fontFamily
                            font.pixelSize: 14
                        }
                        Text {
                            text: "был(а) недавно"
                            color: Theme.hint
                            font.family: Theme.fontFamily
                            font.pixelSize: 13
                        }
                        Text {
                            visible: App.prefs.getBool("hide_avatar")
                            text: "Другие видят заглушку вместо аватара"
                            color: Theme.hint
                            font.family: Theme.fontFamily
                            font.pixelSize: 12
                        }
                    }
                }

                AvatarCircle {
                    visible: !PcBuild
                    id: avatar
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top: parent.top
                    seed: App.prefs.getBool("hide_avatar") ? 0 : App.session.userId
                    label: App.prefs.getBool("hide_avatar") ? "?" : App.session.displayName
                    imageSource: App.prefs.getBool("hide_avatar") ? "" : App.auth.myAvatarUrl
                    size: 120
                    MouseArea {
                        anchors.fill: parent
                        onClicked: root.avatarRequested()
                    }
                }
                Text {
                    id: nameLine
                    visible: !PcBuild
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top: avatar.bottom
                    anchors.topMargin: 8
                    text: App.session.displayName
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.sp(22)
                    font.weight: Font.DemiBold
                }
                Text {
                    id: nickLine
                    visible: !PcBuild
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top: nameLine.bottom
                    anchors.topMargin: 2
                    text: App.session.nickname.length ? ("@" + App.session.nickname) : "ник не задан"
                    color: Theme.muted
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.sp(14)
                }
                Text {
                    id: seenLine
                    visible: !PcBuild
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top: nickLine.bottom
                    anchors.topMargin: 4
                    text: "был(а) недавно"
                    color: Theme.hint
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.sp(13)
                }
                Text {
                    id: avatarHint
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top: seenLine.bottom
                    anchors.topMargin: 4
                    visible: !PcBuild && App.prefs.getBool("hide_avatar")
                    text: "Другие видят заглушку вместо аватара"
                    color: Theme.hint
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.sp(12)
                }
            }

            SoftCard {
                visible: !PcBuild
                width: col.width - 32
                height: visible ? infoCol.implicitHeight + 28 : 0
                Column {
                    id: infoCol
                    x: 16
                    y: 14
                    width: parent.width - 32
                    spacing: 12
                    Column {
                        width: parent.width
                        spacing: 2
                        Text { text: "ID"; color: Theme.hint; font.family: Theme.fontFamily; font.pixelSize: 12 }
                        Text { text: App.session.publicId; color: Theme.ink; font.family: Theme.fontFamily; font.pixelSize: 16; font.weight: Font.DemiBold }
                    }
                    Rectangle { width: parent.width; height: 1; color: Theme.divider }
                    Column {
                        width: parent.width
                        spacing: 2
                        Text { text: "Имя пользователя"; color: Theme.hint; font.family: Theme.fontFamily; font.pixelSize: 12 }
                        Text { text: App.session.nickname.length ? ("@" + App.session.nickname) : "—"; color: Theme.ink; font.family: Theme.fontFamily; font.pixelSize: 16; font.weight: Font.DemiBold }
                    }
                    Rectangle { width: parent.width; height: 1; color: Theme.divider }
                    Column {
                        width: parent.width
                        spacing: 2
                        Text { text: "О себе"; color: Theme.hint; font.family: Theme.fontFamily; font.pixelSize: 12 }
                        Text {
                            width: parent.width
                            text: aboutField.text.length ? aboutField.text : "Пока нет статуса"
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: 16
                            font.weight: Font.DemiBold
                            wrapMode: Text.WordWrap
                        }
                    }
                }
            }

            SoftCard {
                width: col.width - 32
                height: form.implicitHeight + 28
                GridLayout {
                    id: form
                    x: 16
                    y: 14
                    width: parent.width - 32
                    columns: PcBuild ? 2 : 1
                    columnSpacing: 16
                    rowSpacing: 8

                    Text {
                        text: "Имя"
                        color: Theme.hint
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(12)
                        Layout.fillWidth: true
                        Layout.row: 0
                        Layout.column: 0
                    }
                    Text {
                        text: "Фамилия"
                        color: Theme.hint
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(12)
                        Layout.fillWidth: true
                        Layout.row: PcBuild ? 0 : 2
                        Layout.column: PcBuild ? 1 : 0
                    }
                    TextField {
                        id: firstField
                        placeholderText: "Имя"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(15)
                        background: Rectangle { radius: 14; color: Theme.fieldBg }
                        Layout.fillWidth: true
                        Layout.maximumWidth: PcBuild ? Math.max(120, (form.width - 16) / 2) : form.width
                        Layout.preferredHeight: 52
                        Layout.row: PcBuild ? 1 : 1
                        Layout.column: 0
                        verticalAlignment: TextInput.AlignVCenter
                        leftPadding: 14
                        rightPadding: 14
                        topPadding: 10
                        bottomPadding: 10
                    }
                    TextField {
                        id: lastField
                        placeholderText: "Фамилия"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(15)
                        background: Rectangle { radius: 14; color: Theme.fieldBg }
                        Layout.fillWidth: true
                        Layout.maximumWidth: PcBuild ? Math.max(120, (form.width - 16) / 2) : form.width
                        Layout.preferredHeight: 52
                        Layout.row: PcBuild ? 1 : 3
                        Layout.column: PcBuild ? 1 : 0
                        verticalAlignment: TextInput.AlignVCenter
                        leftPadding: 14
                        rightPadding: 14
                        topPadding: 10
                        bottomPadding: 10
                    }
                    Text {
                        text: "Ник"
                        color: Theme.hint
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(12)
                        Layout.fillWidth: true
                        Layout.row: PcBuild ? 2 : 4
                        Layout.column: 0
                    }
                    Text {
                        text: "Телефон или почта"
                        color: Theme.hint
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(12)
                        Layout.fillWidth: true
                        Layout.row: PcBuild ? 2 : 7
                        Layout.column: PcBuild ? 1 : 0
                    }
                    TextField {
                        id: nickField
                        placeholderText: "latin_nick"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(15)
                        background: Rectangle { radius: 14; color: Theme.fieldBg }
                        Layout.fillWidth: true
                        Layout.maximumWidth: PcBuild ? Math.max(120, (form.width - 16) / 2) : form.width
                        Layout.preferredHeight: 52
                        Layout.row: PcBuild ? 3 : 5
                        Layout.column: 0
                        verticalAlignment: TextInput.AlignVCenter
                        leftPadding: 14
                        rightPadding: 14
                        topPadding: 10
                        bottomPadding: 10
                    }
                    TextField {
                        id: contactField
                        placeholderText: "Контакт"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(15)
                        background: Rectangle { radius: 14; color: Theme.fieldBg }
                        Layout.fillWidth: true
                        Layout.maximumWidth: PcBuild ? Math.max(120, (form.width - 16) / 2) : form.width
                        Layout.preferredHeight: 52
                        Layout.row: PcBuild ? 3 : 8
                        Layout.column: PcBuild ? 1 : 0
                        verticalAlignment: TextInput.AlignVCenter
                        leftPadding: 14
                        rightPadding: 14
                        topPadding: 10
                        bottomPadding: 10
                    }
                    Text {
                        Layout.fillWidth: true
                        Layout.columnSpan: PcBuild ? 2 : 1
                        Layout.row: PcBuild ? 4 : 6
                        Layout.column: 0
                        text: "Только латиница, цифры, _ и точка. От 3 символов."
                        color: Theme.muted
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(12)
                        wrapMode: Text.WordWrap
                    }
                    Text {
                        visible: App.prefs.getBool("hide_contact")
                        text: "Скрыт для других в конфиденциальности. Здесь вы его всё равно видите."
                        color: Theme.muted
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(12)
                        wrapMode: Text.WordWrap
                        Layout.fillWidth: true
                        Layout.columnSpan: PcBuild ? 2 : 1
                        Layout.row: PcBuild ? 5 : 9
                        Layout.column: 0
                    }
                    Text {
                        text: "О себе"
                        color: Theme.hint
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(12)
                        Layout.fillWidth: true
                        Layout.columnSpan: PcBuild ? 2 : 1
                        Layout.row: PcBuild ? 6 : 10
                        Layout.column: 0
                    }
                    TextField {
                        id: aboutField
                        placeholderText: "Коротко о себе"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(15)
                        wrapMode: TextInput.Wrap
                        background: Rectangle { radius: 14; color: Theme.fieldBg }
                        Layout.fillWidth: true
                        Layout.preferredHeight: 52
                        Layout.columnSpan: PcBuild ? 2 : 1
                        Layout.row: PcBuild ? 7 : 11
                        Layout.column: 0
                        verticalAlignment: TextInput.AlignVCenter
                        leftPadding: 14
                        rightPadding: 14
                        topPadding: 10
                        bottomPadding: 10
                    }

                    Rectangle {
                        radius: 14
                        color: Theme.primary
                        Layout.preferredWidth: PcBuild ? 180 : -1
                        Layout.fillWidth: !PcBuild
                        Layout.preferredHeight: 44
                        Layout.alignment: Qt.AlignLeft
                        Layout.row: PcBuild ? 8 : 12
                        Layout.column: 0
                        Layout.columnSpan: PcBuild ? 1 : 1
                        Text {
                            anchors.centerIn: parent
                            text: "Сохранить"
                            color: Theme.primaryText
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(15)
                            font.weight: Font.DemiBold
                        }
                        MouseArea { anchors.fill: parent; onClicked: root.save() }
                    }
                    Text {
                        visible: root.note.length > 0
                        text: root.note
                        color: root.noteError ? Theme.danger : Theme.teacherTagText
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(13)
                        wrapMode: Text.WordWrap
                        Layout.fillWidth: true
                        Layout.columnSpan: PcBuild ? 2 : 1
                        Layout.row: PcBuild ? 9 : 13
                        Layout.column: 0
                    }
                }
            }

            SoftCard {
                width: col.width - 32
                height: meta.implicitHeight + 28
                Column {
                    id: meta
                    x: 16
                    y: 14
                    width: parent.width - 32
                    spacing: 10
                    Text { text: "ID"; color: Theme.hint; font.family: Theme.fontFamily; font.pixelSize: Theme.sp(12) }
                    Text {
                        text: App.session.publicId
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(16)
                        font.weight: Font.DemiBold
                    }
                    Rectangle { width: parent.width; height: 1; color: Theme.divider }
                    Text { text: "Роль"; color: Theme.hint; font.family: Theme.fontFamily; font.pixelSize: Theme.sp(12) }
                    Text {
                        text: Theme.roleTitle(App.session.role)
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(16)
                        font.weight: Font.DemiBold
                    }
                    Rectangle {
                        width: parent.width
                        height: 1
                        color: Theme.divider
                        visible: App.session.schoolName.length > 0 || App.session.className.length > 0
                    }
                    Text {
                        visible: App.session.schoolName.length > 0 || App.session.className.length > 0
                        text: "Школа / класс"
                        color: Theme.hint
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(12)
                    }
                    Text {
                        visible: App.session.schoolName.length > 0 || App.session.className.length > 0
                        width: parent.width
                        text: [App.session.schoolName, App.session.className].filter(function (s) { return s && s.length }).join(" · ")
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(16)
                        font.weight: Font.DemiBold
                        wrapMode: Text.WordWrap
                    }
                    Rectangle { width: parent.width; height: 1; color: Theme.divider }
                    Rectangle {
                        width: parent.width
                        height: 44
                        radius: 14
                        color: Theme.fieldBg
                        Text {
                            anchors.centerIn: parent
                            text: "Конфиденциальность"
                            color: Theme.ink
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(15)
                        }
                        MouseArea { anchors.fill: parent; onClicked: root.privacyRequested() }
                    }
                }
            }
        }
    }
}
