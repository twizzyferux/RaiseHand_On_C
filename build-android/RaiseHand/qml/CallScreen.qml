import QtQuick
import RaiseHand

Item {
    id: root
    readonly property bool live: App.call.state === "active" || App.call.state === "ringing"
    property real reveal: live ? 1 : 0
    visible: live || reveal > 0.02
    opacity: reveal
    Behavior on reveal { NumberAnimation { duration: Theme.anim(220); easing.type: Easing.OutCubic } }

    Rectangle {
        anchors.fill: parent
        color: PcBuild ? "#66000000" : Theme.bg
    }

    Item {
        id: stage
        anchors.fill: PcBuild ? undefined : parent
        anchors.centerIn: PcBuild ? parent : undefined
        width: PcBuild ? Math.min(460, parent.width - 64) : parent.width
        height: PcBuild ? Math.min(640, parent.height - 64) : parent.height
        Rectangle {
            visible: PcBuild
            anchors.fill: parent
            radius: 28
            color: Theme.bg
        }
    }

    Column {
        anchors.left: stage.left
        anchors.right: stage.right
        anchors.top: stage.top
        anchors.topMargin: PcBuild ? 24 : Theme.safeTop + 28
        anchors.leftMargin: 20
        anchors.rightMargin: 20
        spacing: 14

        Text {
            width: parent.width
            text: App.call.incoming ? "Входящий звонок" : (App.call.video ? "Видеозвонок" : "Звонок")
            wrapMode: Text.WordWrap
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: 28
            font.weight: Font.DemiBold
            font.italic: false
        }
        Text {
            width: parent.width
            wrapMode: Text.WordWrap
            text: App.call.incoming
                  ? "Можно ответить или сбросить. Звонок идёт через сервер."
                  : (App.call.state === "ringing"
                     ? "Ждём, пока человек ответит."
                     : "Вы на связи. Звук и картинка идут через сервер короткими кусками.")
            color: Theme.muted
            font.family: Theme.fontFamily
            font.pixelSize: 15
            font.italic: false
        }

        Item {
            width: parent.width
            height: 52
            AvatarCircle {
                y: 2
                size: 48
                seed: App.call.peerId
                label: App.call.peerName
                imageSource: App.call.peerAvatar
                showLabel: true
            }
            Column {
                x: 60
                width: parent.width - 60
                y: 6
                spacing: 2
                Text {
                    width: parent.width
                    text: App.call.peerName
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 17
                    font.weight: Font.DemiBold
                    font.italic: false
                    elide: Text.ElideRight
                }
                Text {
                    width: parent.width
                    text: App.call.state === "active"
                          ? ((App.call.video ? "Видео · " : "Звонок · ") + App.call.clock)
                          : (App.call.incoming ? "Вам звонят" : "Вызов")
                    color: Theme.muted
                    font.family: Theme.fontFamily
                    font.pixelSize: 13
                    font.italic: false
                    elide: Text.ElideRight
                }
            }
        }

        Text {
            width: parent.width
            visible: App.call.detail.length > 0 && App.call.detail !== "Проверка"
            height: visible ? implicitHeight : 0
            wrapMode: Text.WordWrap
            text: App.call.detail
            color: Theme.danger
            font.family: Theme.fontFamily
            font.pixelSize: 13
            font.italic: false
        }

        Item {
            width: parent.width
            height: App.call.cameraOn ? 220 : 0
            visible: height > 0

            CallVideoItem {
                anchors.fill: parent
                radius: 22
                call: App.call
            }
            KitIconButton {
                visible: App.call.cameraCount > 1
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.rightMargin: 10
                anchors.topMargin: 10
                iconName: "camera"
                filled: true
                iconSize: 18
                onClicked: App.call.switchCamera()
            }
        }

        Rectangle {
            width: parent.width
            height: 92
            radius: 22
            color: Theme.card

            Column {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 10
                Text {
                    text: App.call.muted ? "Микрофон выключен" : "Ваш микрофон"
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: 15
                    font.weight: Font.DemiBold
                    font.italic: false
                }
                Row {
                    spacing: 5
                    height: 28
                    Repeater {
                        model: 5
                        delegate: Item {
                            required property int index
                            width: 6
                            height: 28
                            Rectangle {
                                anchors.horizontalCenter: parent.horizontalCenter
                                anchors.bottom: parent.bottom
                                width: 6
                                radius: 3
                                color: Theme.primary
                                opacity: App.call.muted ? 0.25 : 1
                                height: App.call.muted ? 8 : Math.max(8, App.call.micLevel * (index + 1) * 7)
                                Behavior on height { NumberAnimation { duration: Theme.anim(80) } }
                            }
                        }
                    }
                }
            }
        }
    }

    Row {
        id: controls
        anchors.horizontalCenter: stage.horizontalCenter
        anchors.bottom: stage.bottom
        anchors.bottomMargin: PcBuild ? 20 : Theme.homePad + 18
        spacing: 14

        Column {
            spacing: 6
            width: Math.max(68, rootMic.implicitWidth)
            KitIconButton {
                anchors.horizontalCenter: parent.horizontalCenter
                width: 56
                height: 56
                iconName: App.call.muted ? "mic-off" : "mic"
                filled: !App.call.muted
                iconSize: 24
                opacity: App.call.muted ? 0.45 : 1
                onClicked: App.call.toggleMute()
            }
            Text {
                id: rootMic
                anchors.horizontalCenter: parent.horizontalCenter
                text: App.call.muted ? "Выкл" : "Микрофон"
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 12
                font.italic: false
            }
        }

        Column {
            visible: App.call.incoming && App.call.state === "ringing"
            spacing: 6
            width: Math.max(72, acceptLabel.implicitWidth)
            Rectangle {
                anchors.horizontalCenter: parent.horizontalCenter
                width: 64
                height: 64
                radius: 32
                color: "#2F9E62"
                Text {
                    anchors.centerIn: parent
                    text: "✓"
                    color: "white"
                    font.pixelSize: 26
                    font.family: Theme.fontFamily
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: App.call.accept()
                }
            }
            Text {
                id: acceptLabel
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Ответить"
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 12
                font.italic: false
            }
        }

        Column {
            spacing: 6
            width: Math.max(72, hangupLabel.implicitWidth)
            Rectangle {
                anchors.horizontalCenter: parent.horizontalCenter
                width: 64
                height: 64
                radius: 32
                color: Theme.stop
                SmoothImage {
                    anchors.centerIn: parent
                    width: 26
                    height: 26
                    source: Theme.kit("phone-off", "onaccent")
                    fillMode: Image.PreserveAspectFit
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: App.call.hangup()
                }
            }
            Text {
                id: hangupLabel
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Завершить"
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 12
                font.italic: false
            }
        }

        Column {
            spacing: 6
            width: Math.max(68, cameraLabel.implicitWidth)
            KitIconButton {
                anchors.horizontalCenter: parent.horizontalCenter
                width: 56
                height: 56
                iconName: App.call.cameraOn ? "video" : "video-off"
                filled: App.call.cameraOn
                iconSize: 24
                opacity: App.call.cameraOn ? 1 : 0.45
                onClicked: App.call.toggleCamera()
            }
            Text {
                id: cameraLabel
                anchors.horizontalCenter: parent.horizontalCenter
                text: App.call.cameraOn ? "Камера" : "Без видео"
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 12
                font.italic: false
            }
        }

        Column {
            spacing: 6
            width: Math.max(68, speakerLabel.implicitWidth)
            KitIconButton {
                anchors.horizontalCenter: parent.horizontalCenter
                width: 56
                height: 56
                iconName: App.call.speakerOn ? "volume" : "volume-off"
                filled: App.call.speakerOn
                iconSize: 24
                opacity: App.call.speakerOn ? 1 : 0.45
                onClicked: App.call.toggleSpeaker()
            }
            Text {
                id: speakerLabel
                anchors.horizontalCenter: parent.horizontalCenter
                text: App.call.speakerOn ? "Динамик" : "Тихо"
                color: Theme.muted
                font.family: Theme.fontFamily
                font.pixelSize: 12
                font.italic: false
            }
        }
    }
}
