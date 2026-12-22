import QtQuick
import RaiseHand

// Форма спрайта, цвет — из акцента. Готовый PNG не перекрашивается умножением.
Item {
    id: root
    property string name: ""
    property string mask: "idle"
    property color tint: Theme.primary

    implicitWidth: 24
    implicitHeight: 24

    SmoothImage {
        id: glyph
        anchors.fill: parent
        visible: false
        asynchronous: false
        mipmap: false
        fillMode: Image.PreserveAspectFit
        source: root.name.length ? Theme.kit(root.name, root.mask) : ""
    }

    ShaderEffect {
        anchors.fill: parent
        visible: root.name.length > 0
        property var source: glyph
        property color tint: root.tint
        fragmentShader: "qrc:/shaders/accentGlyph.frag.qsb"
    }
}
