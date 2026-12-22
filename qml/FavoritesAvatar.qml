import QtQuick
import RaiseHand

Item {
    id: root
    property real size: 60
    width: size
    height: size

    Rectangle {
        anchors.fill: parent
        radius: width / 2
        gradient: Gradient {
            GradientStop { position: 0.0; color: Qt.lighter(Theme.primary, 1.45) }
            GradientStop { position: 1.0; color: Theme.primary }
        }
    }

    SmoothImage {
        anchors.centerIn: parent
        width: parent.width * 0.46
        height: parent.height * 0.46
        source: Theme.kit("bookmark-filled", "onaccent")
        fillMode: Image.PreserveAspectFit
    }
}
