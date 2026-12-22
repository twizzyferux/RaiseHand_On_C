import QtQuick
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal backRequested()

    property string notice: ""
    property string errorText: ""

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
        title: I18n.t("password")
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

            SettingsSectionLabel { label: "Новый пароль"; width: col.width - 32 }

            SoftCard {
                width: col.width - 32
                height: fields.implicitHeight + 28
                GridLayout {
                    id: fields
                    x: 16
                    y: 14
                    width: parent.width - 32
                    columns: PcBuild ? 2 : 1
                    columnSpacing: 12
                    PasswordField {
                        id: newField
                        Layout.fillWidth: true
                        Layout.maximumWidth: PcBuild ? Math.max(120, (fields.width - 12) / 2) : fields.width
                        Layout.preferredHeight: 56
                        placeholderText: "Новый пароль"
                        onTextChanged: { root.errorText = ""; root.notice = "" }
                    }
                    PasswordField {
                        id: repeatField
                        Layout.fillWidth: true
                        Layout.maximumWidth: PcBuild ? Math.max(120, (fields.width - 12) / 2) : fields.width
                        Layout.preferredHeight: 56
                        placeholderText: "Повторите пароль"
                        onTextChanged: { root.errorText = ""; root.notice = "" }
                    }
                }
            }

            PasswordMeter {
                password: newField.text
                width: col.width - 32
            }

            Text {
                visible: root.errorText.length > 0
                width: col.width - 32
                text: root.errorText
                color: Theme.danger
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(13)
                wrapMode: Text.WordWrap
            }
            Text {
                visible: root.notice.length > 0
                width: col.width - 32
                text: root.notice
                color: Theme.teacherTagText
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(13)
                wrapMode: Text.WordWrap
            }

            GlassButton {
                text: "Сохранить"
                preferredWidth: Math.min(col.width - 32, 340)
                onClicked: {
                    root.errorText = ""
                    root.notice = ""
                    if (App.auth.setNewPassword(newField.text, repeatField.text)) {
                        newField.text = ""
                        repeatField.text = ""
                        root.notice = "Пароль обновлён"
                    } else {
                        root.errorText = App.auth.lastError || "Не удалось сохранить пароль"
                    }
                }
            }
        }
    }
}
