import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal nextRequested()
    signal backRequested()

    FileDialog {
        id: fileDialog
        title: "Скриншот или фото"
        nameFilters: ["Изображения (*.png *.jpg *.jpeg *.webp)", "Все файлы (*)"]
        onAccepted: {
            const url = selectedFile.toString()
            App.auth.setProofPath(url)
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Text {
            text: "Подтверждение"
            color: Theme.ink
            font.family: Theme.fontFamily
            font.pixelSize: PcBuild ? 32 : 28
            font.bold: true
        }

        Text {
            Layout.topMargin: 16
            Layout.fillWidth: true
            text: "Прикрепите фото или скриншот из школьного приложения,\nгде видно, что вы учитель."
            color: Theme.muted
            font.family: Theme.fontFamily
            font.pixelSize: 15
            wrapMode: Text.WordWrap
        }

        Item { height: 20 }

        GlassButton {
            Layout.fillWidth: true
            Layout.maximumWidth: PcBuild ? root.width : 340
            Layout.alignment: Qt.AlignHCenter
            preferredHeight: 52
            text: "Выбрать файл"
            onClicked: fileDialog.open()
        }

        Text {
            visible: App.auth.proofFileName.length > 0 || App.auth.infoMessage.length > 0
            text: App.auth.proofFileName.length > 0
                  ? ("Файл: " + App.auth.proofFileName)
                  : App.auth.infoMessage
            color: Theme.muted
            font.family: Theme.fontFamily
            font.pixelSize: 13
            Layout.topMargin: 10
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
        }

        GridLayout {
            columns: PcBuild ? 2 : 1
            columnSpacing: 10
            rowSpacing: 10
            Layout.fillWidth: true
            Layout.topMargin: 16

            GlassButton {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                Layout.preferredWidth: 1
                Layout.minimumWidth: 0
                preferredHeight: 52
                text: "Отправить на проверку"
                onClicked: App.auth.submitTeacherProof()
            }

            GlassButton {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                Layout.preferredWidth: 1
                Layout.minimumWidth: 0
                preferredHeight: 52
                primary: false
                text: "Проверить статус"
                onClicked: App.auth.checkTeacherProofStatus()
            }
        }

        Text {
            visible: App.auth.lastError.length > 0
            text: App.auth.lastError
            color: Theme.danger
            font.family: Theme.fontFamily
            font.pixelSize: 13
            Layout.topMargin: 12
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
        }
        Text {
            visible: App.auth.infoMessage.length > 0 && App.auth.lastError.length === 0
            text: App.auth.infoMessage
            color: Theme.primary
            font.family: Theme.fontFamily
            font.pixelSize: 13
            Layout.topMargin: 8
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
        }

        Item { Layout.fillHeight: true }

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: 56
            SpriteButton {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter
            kind: "next"
            text: "Далее →"
            preferredWidth: PcBuild ? parent.width : Math.min(parent.width, 340)
            onClicked: {
                if (!App.auth.teacherApproved) {
                    // повторно спросить статус у сервера
                    if (!App.auth.checkTeacherProofStatus() || !App.auth.teacherApproved)
                        return
                }
                root.nextRequested()
            }
            }
        }
    }
}
