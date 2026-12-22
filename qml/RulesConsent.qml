import QtQuick
import QtQuick.Controls
import RaiseHand

Item {
    id: root
    implicitWidth: line.implicitWidth
    implicitHeight: Math.max(line.implicitHeight, 28)

    Text {
        id: line
        width: parent.width
        horizontalAlignment: Text.AlignHCenter
        wrapMode: Text.WordWrap
        textFormat: Text.RichText
        text: "Нажимая «Далее», вы соглашаетесь с <a href='rules' style='color:#6A5AC8'>правилами RaiseHand</a>"
        color: Theme.muted
        font.family: Theme.fontFamily
        font.pixelSize: 12
        onLinkActivated: rulesDialog.open()
    }

    TapHandler {
        cursorShape: Qt.PointingHandCursor
        onTapped: rulesDialog.open()
    }

    AppPopup {
        id: rulesDialog
        parent: Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(parent.width - 40, 360)
        height: Math.min(parent.height - 80, 420)
        modal: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        background: Rectangle {
            radius: 18
            color: Theme.card
            border.color: Theme.stroke
            border.width: 1
        }
        Column {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 10
            Text {
                text: "Правила RaiseHand"
                color: Theme.ink
                font.family: Theme.fontFamily
                font.pixelSize: Theme.sp(18)
                font.weight: Font.DemiBold
            }
            Flickable {
                width: parent.width
                height: parent.height - 90
                contentHeight: rulesText.implicitHeight
                clip: true
                Text {
                    id: rulesText
                    width: parent.width
                    text: "Версия 2026-11-24.\n\n"
                          + "1. Не передавайте пароль и код входа другим людям.\n"
                          + "2. В чатах нельзя оскорблять, угрожать и рассылать спам.\n"
                          + "3. Контакт, аватар, статус и общие группы можно скрыть в настройках.\n"
                          + "4. Кто может писать вам, задаётся отдельно: все, только контакты или никто.\n"
                          + "5. Прочтения и индикатор «печатает…» можно выключить.\n"
                          + "6. Если не заходить дольше выбранного срока, аккаунт удаляется при следующем входе.\n"
                          + "7. Удаление аккаунта стирает профиль без восстановления."
                    color: Theme.ink
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.sp(14)
                    wrapMode: Text.WordWrap
                }
            }
            Rectangle {
                width: parent.width
                height: 40
                radius: 14
                color: Theme.primary
                Text {
                    anchors.centerIn: parent
                    text: "Закрыть"
                    color: Theme.primaryText
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.sp(14)
                    font.weight: Font.DemiBold
                }
                MouseArea { anchors.fill: parent; onClicked: rulesDialog.close() }
            }
        }
    }
}
