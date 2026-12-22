import QtQuick
import RaiseHand

Item {
    id: root
    property string title: ""
    property string hint: ""
    property var options: [] // [{id, label}]
    property string prefKey: ""
    property bool showDivider: false
    property string current: ""
    signal selected(string id)

    width: {
        if (!parent)
            return 320
        const l = parent.leftPadding || 0
        const r = parent.rightPadding || 0
        return Math.max(0, parent.width - l - r)
    }
    height: col.implicitHeight + 20

    function refresh() {
        current = App.prefs.getString(root.prefKey)
    }

    Component.onCompleted: refresh()
    Connections {
        target: App.prefs
        function onChanged() { root.refresh() }
    }

    Column {
        id: col
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.leftMargin: 16
        anchors.rightMargin: 16
        anchors.top: parent.top
        anchors.topMargin: 10
        spacing: 8

        Text {
            visible: root.title.length > 0
            width: parent.width
            text: root.title
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: Theme.sp(15)
            font.italic: false
            wrapMode: Text.WordWrap
        }
        Text {
            visible: root.hint.length > 0
            width: parent.width
            text: root.hint
            color: Theme.muted
            font.family: Theme.fontFamily
            font.pixelSize: Theme.sp(12)
            font.italic: false
            wrapMode: Text.WordWrap
        }

        Flow {
            width: parent.width
            spacing: 8
            Repeater {
                model: root.options
                delegate: Rectangle {
                    required property var modelData
                    readonly property bool selected: root.current === String(modelData.id)
                    height: 36
                    width: chipTxt.implicitWidth + 24
                    radius: 12
                    color: selected ? (Theme.dark ? "#332A2640" : Theme.card) : Theme.fieldBg
                    border.width: selected ? 1.5 : 0
                    border.color: Theme.primary
                    Behavior on color { ColorAnimation { duration: Theme.anim(140) } }
                    Behavior on border.width { NumberAnimation { duration: Theme.anim(140) } }
                    Text {
                        id: chipTxt
                        anchors.centerIn: parent
                        text: modelData.label
                        color: selected ? Theme.primary : Theme.ink
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.sp(14)
                        font.weight: selected ? Font.DemiBold : Font.Normal
                        font.italic: false
                    }
                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            App.prefs.setString(root.prefKey, String(modelData.id))
                            root.selected(String(modelData.id))
                        }
                    }
                }
            }
        }
    }

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.leftMargin: 16
        anchors.bottom: parent.bottom
        height: 1
        color: Theme.divider
        visible: root.showDivider
    }
}
