import QtQuick
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal loginRequested()
    signal studentRequested()
    signal teacherRequested()
    // legacy
    signal continueRequested()

    property int slide: 0
    property int pendingSlide: 0
    property real copyFade: 1

    function setSlide(i) {
        if (i === slide && !fadeOut.running)
            return
        pendingSlide = i
        fadeIn.stop()
        fadeOut.restart()
    }

    NumberAnimation {
        id: fadeOut
        target: root
        property: "copyFade"
        to: 0
        duration: Theme.anim(140)
        easing.type: Easing.OutCubic
        onFinished: {
            root.slide = root.pendingSlide
            fadeIn.restart()
        }
    }
    NumberAnimation {
        id: fadeIn
        target: root
        property: "copyFade"
        to: 1
        duration: Theme.anim(200)
        easing.type: Easing.OutCubic
    }
    readonly property var slides: [
        {
            title: "Не бойся\nподнять руку",
            subtitle: "Отправляйте вопросы учителю\nв чате. Получайте ответы\nбыстро и без стеснения."
        },
        {
            title: "Задавай\nвопросы смело",
            subtitle: "Учитель ответит в чате\nкласса — быстро, понятно\nи без стеснения."
        },
        {
            title: "Помогай\nодноклассникам",
            subtitle: "Делись знаниями\nи поддерживай тех,\nкому сейчас трудно."
        }
    ]

    Timer {
        interval: 5000
        running: true
        repeat: true
        onTriggered: root.setSlide((root.slide + 1) % root.slides.length)
    }

    Rectangle { anchors.fill: parent; color: Theme.bg }

    RowLayout {
        anchors.fill: parent
        visible: PcBuild
        spacing: 0

        Item {
            Layout.fillWidth: true
            Layout.preferredWidth: 480
            Layout.minimumWidth: 340
            Layout.maximumWidth: 560
            Layout.fillHeight: true

            Column {
                id: copy
                width: Math.max(280, parent.width - 84)
                x: Math.max(28, (parent.width - width) / 2)
                y: Math.max(16, (parent.height - height) / 2)
                spacing: 0

                SmoothImage {
                    width: 232
                    height: 42
                    source: Theme.wordmark
                    fillMode: Image.PreserveAspectFit
                }

                Text {
                    width: copy.width
                    topPadding: 28
                    text: root.slides[root.slide].title
                    opacity: root.copyFade
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: copy.width < 400 ? 32 : 40
                    font.weight: Font.Bold
                    font.italic: false
                    lineHeight: 1.08
                    wrapMode: Text.WordWrap
                }

                Text {
                    width: Math.min(copy.width, 420)
                    topPadding: 14
                    text: root.slides[root.slide].subtitle
                    opacity: root.copyFade
                    color: Theme.muted
                    font.family: Theme.fontFamily
                    font.pixelSize: 20
                    font.italic: false
                    lineHeight: 1.35
                    wrapMode: Text.WordWrap
                }

                Item {
                    width: copy.width
                    height: 29
                    Row {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.bottom: parent.bottom
                        spacing: 6
                        Repeater {
                            model: 3
                            Rectangle {
                                width: index === root.slide ? 16 : 7
                                height: 7
                                radius: 4
                                color: index === root.slide ? Theme.dotOn : Qt.rgba(106 / 255, 90 / 255, 200 / 255, 0.35)
                                Behavior on width { NumberAnimation { duration: Theme.anim(180); easing.type: Easing.OutCubic } }
                                MouseArea { anchors.fill: parent; onClicked: root.setSlide(index) }
                            }
                        }
                    }
                }

                Text {
                    width: copy.width
                    topPadding: 18
                    horizontalAlignment: Text.AlignHCenter
                    text: "Присоединяйтесь как…"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 20
                    font.weight: Font.DemiBold
                    font.italic: false
                }

                Item { width: copy.width; height: 14 }

                SpriteButton {
                    kind: "student"
                    text: "Я Ученик"
                    preferredWidth: copy.width
                    onClicked: root.studentRequested()
                }

                Item { width: copy.width; height: 10 }

                SpriteButton {
                    kind: "teacher"
                    text: "Я Учитель"
                    preferredWidth: copy.width
                    onClicked: root.teacherRequested()
                }

                Text {
                    width: copy.width
                    topPadding: 16
                    horizontalAlignment: Text.AlignHCenter
                    textFormat: Text.RichText
                    text: "Уже зарегистрированы? <a href='login' style='color:#6A5AC8;text-decoration:none;font-weight:600;font-style:normal'>Войти</a>"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 17
                    font.italic: false
                    onLinkActivated: root.loginRequested()
                }
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            Rectangle {
                anchors.fill: parent
                gradient: Gradient {
                    GradientStop { position: 0.0; color: "#E4DDF0" }
                    GradientStop { position: 0.45; color: "#E7E1DA" }
                    GradientStop { position: 1.0; color: "#E7E1DA" }
                }
            }

            WelcomeCircle {
                anchors.fill: parent
                anchors.margins: 12
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        visible: !PcBuild
        spacing: 0

        ColumnLayout {
            Layout.fillWidth: true
            Layout.leftMargin: Theme.pagePadding
            Layout.rightMargin: Theme.pagePadding
            Layout.topMargin: 40
            spacing: 0

            Row {
                spacing: 8
                SmoothImage {
                    width: 34; height: 34
                    source: Theme.logo
                }
                SmoothImage {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 121
                    height: 22
                    source: Theme.wordmark
                    fillMode: Image.PreserveAspectFit
                }
            }

            Item { height: 28 }

            Text {
                Layout.fillWidth: true
                Layout.preferredHeight: 120
                text: root.slides[root.slide].title
                opacity: root.copyFade
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 34
                font.italic: false
                font.weight: Font.DemiBold
                wrapMode: Text.WordWrap
            }

            Text {
                Layout.fillWidth: true
                Layout.preferredHeight: 78
                text: root.slides[root.slide].subtitle
                opacity: root.copyFade
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 16
                font.italic: false
                wrapMode: Text.WordWrap
            }

            Item { height: 18 }

            Row {
                Layout.alignment: Qt.AlignHCenter
                spacing: 8
                Repeater {
                    model: 3
                    Rectangle {
                        width: index === root.slide ? 18 : 10
                        height: 10
                        radius: 5
                        color: index === root.slide ? Theme.dotOn : Theme.dotOff
                        Behavior on width { NumberAnimation { duration: Theme.anim(180); easing.type: Easing.OutCubic } }
                        MouseArea { anchors.fill: parent; onClicked: root.setSlide(index) }
                    }
                }
            }

            Item { height: 28 }

            Text {
                Layout.alignment: Qt.AlignHCenter
                text: "Присоединяйтесь как…"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 18
                font.italic: false
            }

            Item { height: 14 }

            SpriteButton {
                Layout.alignment: Qt.AlignHCenter
                kind: "student"
                text: "Я Ученик"
                preferredWidth: Math.min(root.width - 48, 340)
                onClicked: root.studentRequested()
            }

            Item { height: 12 }

            SpriteButton {
                Layout.alignment: Qt.AlignHCenter
                kind: "teacher"
                text: "Я Учитель"
                preferredWidth: Math.min(root.width - 48, 340)
                onClicked: root.teacherRequested()
            }

            Item { height: 18 }

            Text {
                Layout.alignment: Qt.AlignHCenter
                textFormat: Text.RichText
                text: "Уже зарегистрированы? <a href='login' style='color:#6A5AC8;text-decoration:none;font-weight:700;font-style:normal'>Войти</a>"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: 15
                font.italic: false
                onLinkActivated: root.loginRequested()
            }
        }

        Item { Layout.fillHeight: true }

        Item {
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: Theme.phoneWidth
            Layout.preferredHeight: 200
            WelcomeBubbles {
                anchors.fill: parent
            }
        }
    }
}
