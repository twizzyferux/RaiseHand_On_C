import QtQuick
import RaiseHand

Item {
    id: root
    signal backRequested()

    property string body: ""

    function reload() {
        body = App.logTail(200)
    }
    Component.onCompleted: reload()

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
        title: I18n.t("logs")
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

            Flow {
                width: col.width - 32
                spacing: 12
            Column {
                width: PcBuild ? Math.floor(parent.width * 0.64) : parent.width
                spacing: 8
            SettingsSectionLabel { label: "Последние записи"; width: parent.width }

            SoftCard {
                width: parent.width
                height: Math.max(160, logText.implicitHeight + 28)
                Text {
                    id: logText
                    x: 14
                    y: 14
                    width: parent.width - 28
                    text: root.body
                    color: Theme.muted
                    font.family: "Consolas"
                    font.pixelSize: 12
                    wrapMode: Text.Wrap
                    textFormat: Text.PlainText
                }
            }

            }
            Column {
                width: PcBuild ? Math.max(160, parent.width - Math.floor(parent.width * 0.64) - 12) : parent.width
                spacing: 12
            Text {
                width: parent.width
                text: "Сюда пишутся вход и выход. Если рядом лежит лог исходного приложения, его хвост показан ниже."
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(13)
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
                        text: "Обновить"
                        color: Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(14)
                        font.weight: Font.DemiBold
                    }
                    MouseArea { anchors.fill: parent; onClicked: root.reload() }
                }
                Rectangle {
                    width: (parent.width - 8) / 2
                    height: 44
                    radius: 14
                    color: Theme.fieldBg
                    Text {
                        anchors.centerIn: parent
                        text: "Копировать"
                        color: Theme.primary
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(14)
                        font.weight: Font.DemiBold
                    }
                    MouseArea {
                        anchors.fill: parent
                        onClicked: App.copyText(root.body)
                    }
                }
            }
            }
            }
        }
    }
}
