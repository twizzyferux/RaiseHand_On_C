import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal startRequested()

    readonly property string firstName: {
        const parts = App.session.displayName.trim().split(/\s+/)
        return parts.length > 0 ? parts[0] : "друг"
    }
    readonly property string initials: {
        const parts = App.session.displayName.trim().split(/\s+/)
        let s = ""
        if (parts.length > 0 && parts[0].length > 0)
            s += parts[0][0]
        if (parts.length > 1 && parts[1].length > 0)
            s += parts[1][0]
        return s.toUpperCase()
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Text {
            text: "Всё готово!"
            color: Theme.muted
            font.family: Theme.fontFamily
            font.pixelSize: 14
        }

        Item { height: 20 }

        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            width: 100; height: 100; radius: 50
            gradient: Gradient {
                orientation: Gradient.Horizontal
                GradientStop { position: 0.0; color: "#C4B5FD" }
                GradientStop { position: 1.0; color: "#F9A8D4" }
            }
            Text {
                anchors.centerIn: parent
                text: root.initials
                color: "white"
                font.family: Theme.fontFamily
                font.pixelSize: 32
                font.bold: true
            }
        }

        Text {
            Layout.topMargin: 16
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            text: "Добро пожаловать,\n" + root.firstName + "!"
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: 28
            font.bold: true
        }
        Text {
            Layout.topMargin: 6
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            text: "ID " + App.session.publicId
            color: Theme.hint
            font.family: Theme.fontFamily
            font.pixelSize: 13
        }

        Item { height: 22 }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 56
            radius: 28
            color: Theme.fieldBg
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 22
                anchors.rightMargin: 22
                Text {
                    text: "Класс"
                    color: Theme.muted
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
                Item { Layout.fillWidth: true }
                Text {
                    text: App.session.className || "—"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
            }
        }
        Item { height: 10 }
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 56
            radius: 28
            color: Theme.fieldBg
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 22
                anchors.rightMargin: 22
                Text {
                    text: "Школа"
                    color: Theme.muted
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
                Item { Layout.fillWidth: true }
                Text {
                    text: App.session.schoolName || "—"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
            }
        }
        Item { height: 10 }
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 56
            radius: 28
            color: Theme.fieldBg
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 22
                anchors.rightMargin: 22
                Text {
                    text: "Роль"
                    color: Theme.muted
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
                Item { Layout.fillWidth: true }
                Text {
                    text: Theme.roleTitle(App.session.role)
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 16
                    font.bold: true
                }
            }
        }

        Item { Layout.fillHeight: true }

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: 56
            SpriteButton {
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.verticalCenter: parent.verticalCenter
                kind: "next"
                text: "Начать общение →"
                preferredWidth: Math.min(parent.width, 340)
                onClicked: root.startRequested()
            }
        }
    }
}
