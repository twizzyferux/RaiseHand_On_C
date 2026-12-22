import QtQuick
import RaiseHand

Item {
    id: root
    property string title: ""
    property string hint: ""
    property string prefKey: ""
    property bool showDivider: true
    property bool mirrorPrivacy: false
    property bool on: false

    width: {
        if (!parent)
            return 320
        const l = parent.leftPadding || 0
        const r = parent.rightPadding || 0
        return Math.max(0, parent.width - l - r)
    }
    height: Math.max(52, col.implicitHeight + 18)
    clip: true

    function refresh() {
        on = App.prefs.getBool(root.prefKey)
    }

    Component.onCompleted: refresh()
    Connections {
        target: App.prefs
        function onChanged() { root.refresh() }
    }

    Column {
        id: col
        anchors.left: parent.left
        anchors.right: toggle.left
        anchors.leftMargin: 16
        anchors.rightMargin: 12
        anchors.verticalCenter: parent.verticalCenter
        spacing: 2
        Text {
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
    }

    Rectangle {
        id: toggle
        anchors.right: parent.right
        anchors.rightMargin: 14
        anchors.verticalCenter: parent.verticalCenter
        width: 44; height: 26; radius: 13
        color: root.on ? Theme.primary : Theme.stroke
        Behavior on color { ColorAnimation { duration: Theme.anim(120) } }
        Rectangle {
            width: 20; height: 20; radius: 10
            color: Theme.dark ? "#F2F0F7" : "#FFFFFF"
            anchors.verticalCenter: parent.verticalCenter
            x: root.on ? 22 : 3
            Behavior on x { NumberAnimation { duration: Theme.anim(120) } }
        }
        MouseArea {
            anchors.fill: parent
            onClicked: {
                App.prefs.toggleKey(root.prefKey)
                if (root.mirrorPrivacy && App.session.loggedIn)
                    App.prefs.setPrivacyFor(App.session.publicId, root.prefKey,
                                            App.prefs.getBool(root.prefKey))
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
