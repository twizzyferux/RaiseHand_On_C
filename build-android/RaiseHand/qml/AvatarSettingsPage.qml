import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import RaiseHand

Item {
    id: root
    signal backRequested()

    property string note: ""
    property bool noteError: false

    function apply(ok, okText) {
        noteError = !ok
        note = ok ? okText : (App.auth.lastError || "Не удалось сохранить фото")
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
        title: "Аватар"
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

            SoftCard {
                width: col.width - 32
                height: cardCol.implicitHeight + 36
                Column {
                    id: cardCol
                    x: 16
                    y: 18
                    width: parent.width - 32
                    spacing: 14

                    Item {
                        width: parent.width
                        height: 112
                        AvatarCircle {
                            anchors.horizontalCenter: parent.horizontalCenter
                            seed: App.session.userId
                            label: App.session.displayName
                            imageSource: App.auth.myAvatarUrl
                            size: 112
                        }
                    }
                    Text {
                        width: parent.width
                        horizontalAlignment: Text.AlignHCenter
                        text: "PNG, JPG или WEBP. Фото видно вам в настройках и собеседникам в чатах, пока не включено «Скрыть аватар»."
                        color: Theme.muted
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(13)
                        wrapMode: Text.WordWrap
                    }
                    GlassButton {
                        text: "Выбрать фото"
                        preferredWidth: parent.width
                        onClicked: picker.open()
                    }
                    Rectangle {
                        visible: App.auth.myAvatarUrl.length > 0
                        width: parent.width
                        height: 46
                        radius: 14
                        color: Theme.fieldBg
                        Text {
                            anchors.centerIn: parent
                            text: "Убрать фото"
                            color: Theme.danger
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.sp(15)
                            font.weight: Font.DemiBold
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: root.apply(App.auth.clearMyAvatar(), "Фото убрано")
                        }
                    }
                }
            }

            Text {
                visible: root.note.length > 0
                width: col.width - 32
                text: root.note
                color: root.noteError ? Theme.danger : Theme.teacherTagText
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(13)
                wrapMode: Text.WordWrap
            }
        }
    }

    FileDialog {
        id: picker
        title: "Фото профиля"
        fileMode: FileDialog.OpenFile
        nameFilters: ["Изображения (*.png *.jpg *.jpeg *.webp)"]
        onAccepted: root.apply(App.auth.setMyAvatar(selectedFile), "Фото обновлено")
    }
}
