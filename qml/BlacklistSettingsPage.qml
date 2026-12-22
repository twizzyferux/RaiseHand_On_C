import QtQuick
import RaiseHand

Item {
    id: root
    signal backRequested()

    property var blocked: []
    property string notice: ""

    function reload() {
        blocked = App.prefs.listBlocked(App.session.publicId)
    }
    Component.onCompleted: reload()
    Connections {
        target: App.prefs
        function onChanged() { root.reload() }
    }

    function whenText(iso) {
        if (!iso)
            return ""
        const d = new Date(iso)
        if (isNaN(d.getTime()))
            return ""
        const dd = ("0" + d.getDate()).slice(-2)
        const mm = ("0" + (d.getMonth() + 1)).slice(-2)
        return "с " + dd + "." + mm + "." + d.getFullYear()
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
        title: I18n.t("blacklist")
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

            SettingsSectionLabel { label: "Заблокированные"; width: col.width - 32 }

            SoftCard {
                width: col.width - 32
                height: body.implicitHeight + 8
                Flow {
                    id: body
                    width: parent.width
                    y: 4
                    spacing: 0

                    Item {
                        visible: root.blocked.length === 0
                        width: body.width
                        height: emptyCol.implicitHeight + 28
                        Column {
                            id: emptyCol
                            x: 16
                            y: 14
                            width: parent.width - 32
                            spacing: 6
                            Text {
                                width: parent.width
                                text: "Список пуст"
                                color: Theme.ink
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(16)
                                font.weight: Font.DemiBold
                            }
                            Text {
                                width: parent.width
                                text: "Заблокируйте человека в профиле или отправьте жалобу — он пропадёт из поиска и из списка чатов."
                                color: Theme.muted
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.sp(14)
                                wrapMode: Text.WordWrap
                            }
                        }
                    }

                    Repeater {
                        visible: false
                        model: root.blocked
                        delegate: Item {
                            required property var modelData
                            required property int index
                            width: PcBuild ? Math.floor(body.width / 2) : body.width
                            height: 72
                            Rectangle {
                                visible: !PcBuild && index > 0
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.top: parent.top
                                anchors.leftMargin: 16
                                height: 1
                                color: Theme.stroke
                            }
                            Row {
                                anchors.fill: parent
                                anchors.leftMargin: 14
                                anchors.rightMargin: 14
                                spacing: 12
                                AvatarCircle {
                                    anchors.verticalCenter: parent.verticalCenter
                                    seed: modelData.publicId
                                    label: modelData.name
                                    size: 44
                                }
                                Column {
                                    anchors.verticalCenter: parent.verticalCenter
                                    width: parent.width - unblock.width - 12 - 44 - 12
                                    spacing: 2
                                    Text {
                                        width: parent.width
                                        text: modelData.name || modelData.publicId
                                        color: Theme.ink
                                        font.family: Theme.fontFamily
                                        font.pixelSize: Theme.sp(16)
                                        font.weight: Font.DemiBold
                                        elide: Text.ElideRight
                                    }
                                    Text {
                                        width: parent.width
                                        text: "ID " + modelData.publicId
                                              + (root.whenText(modelData.blockedAt) ? " · " + root.whenText(modelData.blockedAt) : "")
                                        color: Theme.muted
                                        font.family: Theme.fontFamily
                                        font.pixelSize: Theme.sp(12)
                                        elide: Text.ElideRight
                                    }
                                }
                                Rectangle {
                                    id: unblock
                                    anchors.verticalCenter: parent.verticalCenter
                                    width: unblockLab.implicitWidth + 20
                                    height: 34
                                    radius: 12
                                    color: Theme.fieldBg
                                    Text {
                                        id: unblockLab
                                        anchors.centerIn: parent
                                        text: "Разблокировать"
                                        color: Theme.primary
                                        font.family: Theme.fontFamily
                                        font.pixelSize: Theme.sp(13)
                                        font.weight: Font.DemiBold
                                    }
                                    MouseArea {
                                        anchors.fill: parent
                                        onClicked: {
                                            const name = modelData.name || modelData.publicId
                                            App.prefs.unblockUser(App.session.publicId, modelData.publicId)
                                            root.notice = name + " снова в поиске и в чатах"
                                            root.reload()
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            Text {
                width: col.width - 32
                text: root.notice.length > 0
                      ? root.notice
                      : "Им нельзя написать, пока они в списке. Разблокировка сразу возвращает чат."
                color: root.notice.length > 0 ? Theme.teacherTagText : Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(13)
                wrapMode: Text.WordWrap
            }
        }
    }
}
