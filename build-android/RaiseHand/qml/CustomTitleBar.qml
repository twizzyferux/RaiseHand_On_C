import QtQuick
import QtQuick.Controls
import QtQuick.Window
import RaiseHand

// Кастомная title bar для Windows PC. Цвета и wordmark из Theme / assets.
Rectangle {
    id: bar

    property Window window: null
    readonly property bool active: window && window.active
    readonly property bool maximized: window && window.visibility === Window.Maximized

    height: 40
    color: Theme.bg

    // тонкая нижняя линия
    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: 1
        color: Theme.dark ? "#33FFFFFF" : Theme.stroke
    }

    // Wordmark вместо текста
    Image {
        anchors.left: parent.left
        anchors.leftMargin: 14
        anchors.verticalCenter: parent.verticalCenter
        source: Theme.dark
               ? "qrc:/assets/branding/wordmark-dark.png"
               : "qrc:/assets/branding/wordmark-light.png"
        sourceSize.height: 18
        fillMode: Image.PreserveAspectFit
        opacity: bar.active ? 1.0 : 0.55
        smooth: true
        mipmap: true
    }

    // Кнопки справа
    Row {
        id: buttons
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        spacing: 0

        // Minimize — простая линия
        Rectangle {
            width: 46
            height: parent.height
            color: minHover.hovered
                   ? (Theme.dark ? "#33FFFFFF" : "#1A000000")
                   : "transparent"

            Rectangle {
                anchors.centerIn: parent
                width: 12
                height: 1.5
                color: Theme.ink
                opacity: bar.active ? 1.0 : 0.55
            }
            HoverHandler { id: minHover }
            TapHandler {
                onTapped: if (bar.window) bar.window.showMinimized()
            }
        }

        // Maximize / Restore — квадрат или два квадрата
        Rectangle {
            width: 46
            height: parent.height
            color: maxHover.hovered
                   ? (Theme.dark ? "#33FFFFFF" : "#1A000000")
                   : "transparent"

            Item {
                anchors.centerIn: parent
                width: 12
                height: 12
                opacity: bar.active ? 1.0 : 0.55

                // обычный квадрат
                Rectangle {
                    visible: !bar.maximized
                    anchors.fill: parent
                    color: "transparent"
                    border.color: Theme.ink
                    border.width: 1.2
                    radius: 1
                }

                // restore (два смещённых квадрата)
                Item {
                    visible: bar.maximized
                    anchors.fill: parent
                    Rectangle {
                        x: 3; y: 0
                        width: 9; height: 9
                        color: "transparent"
                        border.color: Theme.ink
                        border.width: 1.2
                    }
                    Rectangle {
                        x: 0; y: 3
                        width: 9; height: 9
                        color: Theme.bg
                        border.color: Theme.ink
                        border.width: 1.2
                    }
                }
            }
            HoverHandler { id: maxHover }
            TapHandler {
                onTapped: {
                    if (!bar.window) return
                    if (bar.window.visibility === Window.Maximized)
                        bar.window.showNormal()
                    else
                        bar.window.showMaximized()
                }
            }
        }

        // Close — крестик из двух линий
        Rectangle {
            width: 46
            height: parent.height
            color: closeHover.hovered ? "#E81123" : "transparent"

            Item {
                anchors.centerIn: parent
                width: 12
                height: 12
                opacity: bar.active ? 1.0 : 0.55

                Rectangle {
                    anchors.centerIn: parent
                    width: 12
                    height: 1.4
                    color: closeHover.hovered ? "white" : Theme.ink
                    rotation: 45
                }
                Rectangle {
                    anchors.centerIn: parent
                    width: 12
                    height: 1.4
                    color: closeHover.hovered ? "white" : Theme.ink
                    rotation: -45
                }
            }
            HoverHandler { id: closeHover }
            TapHandler {
                onTapped: if (bar.window) bar.window.close()
            }
        }
    }

    // Перетаскивание + двойной клик
    MouseArea {
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.right: buttons.left
        acceptedButtons: Qt.LeftButton
        onPressed: (mouse) => {
            if (bar.window)
                bar.window.startSystemMove()
        }
        onDoubleClicked: {
            if (!bar.window) return
            if (bar.window.visibility === Window.Maximized)
                bar.window.showNormal()
            else
                bar.window.showMaximized()
        }
    }
}
