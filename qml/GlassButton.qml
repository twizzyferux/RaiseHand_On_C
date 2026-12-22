import QtQuick
import RaiseHand

// Primary / secondary CTA — готовые спрайты btn_next / btn_teacher
Item {
    id: root
    property string text: ""
    property bool primary: true
    property real preferredWidth: 340
    property real preferredHeight: 56
    signal clicked()

    implicitWidth: preferredWidth
    implicitHeight: preferredHeight

    SpriteButton {
        anchors.fill: parent
        kind: root.primary ? "next" : "teacher"
        text: root.text
        preferredWidth: parent.width
        preferredHeight: parent.height
        onClicked: root.clicked()
    }
}
