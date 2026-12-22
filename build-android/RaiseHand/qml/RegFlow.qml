import QtQuick
import QtQuick.Layouts
import RaiseHand

Item {
    id: root
    signal backRequested()
    signal finished()

    property int step: 0
    readonly property var steps: App.auth.draftRole === "teacher"
                                 ? ["name", "password", "work", "proof", "contact", "done"]
                                 : ["name", "password", "school", "contact", "done"]
    readonly property real bar: {
        const key = steps[Math.max(0, Math.min(step, steps.length - 1))]
        if (key === "password") return 0.4
        if (key === "school") return 0.6
        if (key === "work") return 0.55
        if (key === "proof") return 0.75
        if (key === "contact") return 0.85
        if (key === "done") return 1
        return 0.2
    }

    function pageFor(key) {
        if (key === "password") return passwordPage
        if (key === "school") return schoolPage
        if (key === "work") return workPage
        if (key === "proof") return proofPage
        if (key === "contact") return contactPage
        if (key === "done") return donePage
        return namePage
    }

    function bindStep(item) {
        if (!item)
            return
        if (item.nextRequested)
            item.nextRequested.connect(advance)
        if (item.startRequested)
            item.startRequested.connect(function () { root.finished() })
    }

    function advance() {
        if (step < steps.length - 1)
            step++
    }

    function retreat() {
        if (step > 0)
            step--
        else
            backRequested()
    }

    function dismiss() {
        retreat()
        return true
    }

    Rectangle { anchors.fill: parent; color: Theme.bg }

    Item {
        anchors.fill: parent

        Rectangle {
            visible: PcBuild
            anchors.horizontalCenter: panel.horizontalCenter
            y: panel.y + 10
            width: panel.width
            height: panel.height
            radius: 28
            color: "#142E2A36"
        }

        Rectangle {
            id: panel
            anchors.centerIn: parent
            width: PcBuild ? Math.min(640, parent.width - 80) : parent.width
            height: PcBuild ? Math.min(680, parent.height - 64) : parent.height
            radius: PcBuild ? 28 : 0
            color: PcBuild ? "#FFFFFF" : "transparent"

    ColumnLayout {
        anchors.fill: parent
        anchors.leftMargin: PcBuild ? 40 : Theme.pagePadding
        anchors.rightMargin: PcBuild ? 40 : Theme.pagePadding
        anchors.topMargin: PcBuild ? 28 : Theme.pagePadding
        anchors.bottomMargin: PcBuild ? 28 : Theme.pagePadding
        spacing: 0

        RegChrome {
            Layout.fillWidth: true
            caption: App.auth.draftRole === "teacher" ? "Регистрация учителя" : "Регистрация ученика"
            onBackRequested: root.retreat()
        }

        Item { height: 12 }

        RegProgress {
            Layout.fillWidth: true
            progress: root.bar
        }

        Item { height: 8 }

        Item {
            id: stage
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            Repeater {
                model: root.steps
                delegate: Item {
                    required property int index
                    required property string modelData
                    anchors.fill: parent
                    opacity: index === root.step ? 1 : 0
                    visible: opacity > 0.01
                    enabled: index === root.step
                    transform: Translate {
                        x: index === root.step ? 0 : (index > root.step ? 28 : -28)
                        Behavior on x { NumberAnimation { duration: Theme.anim(280); easing.type: Easing.OutCubic } }
                    }
                    z: index === root.step ? 2 : 0
                    Behavior on opacity {
                        NumberAnimation { duration: Theme.anim(280); easing.type: Easing.OutCubic }
                    }

                    Loader {
                        anchors.fill: parent
                        sourceComponent: root.pageFor(modelData)
                        onLoaded: root.bindStep(item)
                    }
                }
            }
        }
    }
        }
    }

    Component { id: namePage; RegName {} }
    Component { id: passwordPage; RegPassword {} }
    Component { id: schoolPage; RegSchool {} }
    Component { id: workPage; RegWork {} }
    Component { id: proofPage; RegProof {} }
    Component { id: contactPage; RegContact {} }
    Component { id: donePage; RegDone {} }
}
