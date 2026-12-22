import QtQuick
import RaiseHand

Item {
    id: root
    property int seed: 0
    property string label: ""
    property string imageSource: ""
    property real size: Theme.avatarSize
    property bool showLabel: true
    width: size
    height: size

    Rectangle {
        anchors.fill: parent
        radius: width / 2
        gradient: Gradient {
            GradientStop { position: 0.0; color: Theme.avatarTop(root.seed) }
            GradientStop { position: 1.0; color: Theme.avatarBottom(root.seed) }
        }
        clip: true

        Image {
            id: photo
            anchors.fill: parent
            visible: root.imageSource.length > 0 && status !== Image.Error
            source: root.imageSource
            fillMode: Image.PreserveAspectCrop
            asynchronous: true
        }

        Text {
            visible: root.showLabel && (root.imageSource.length === 0 || photo.status === Image.Error)
            anchors.centerIn: parent
            text: {
                var t = (root.label || "?").trim()
                if (!t.length) return "?"
                var parts = t.split(/\s+/)
                if (parts.length >= 2)
                    return (parts[0].charAt(0) + parts[1].charAt(0)).toUpperCase()
                return t.length >= 2 ? t.slice(0, 2).toUpperCase() : t.charAt(0).toUpperCase()
            }
            color: "#FFFFFF"
            font.family: Theme.fontFamily
            font.pixelSize: root.size * 0.32
            font.bold: true
        }
    }
}
