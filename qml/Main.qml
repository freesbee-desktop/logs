pragma ComponentBehavior: Bound
import QtQuick
import Freesbee.UI
import Freesbee.Logs

FreesbeeWindow {
    id: win

    required property LogsController controller

    width: 960
    height: 634
    minimumWidth: 820
    minimumHeight: 540
    visible: true
    title: qsTr("Logs")
    appName: qsTr("Logs")
    helpPage: "logs"

    Component.onCompleted: {
        if (win.controller.startDark)
            Theme.dark = true
    }

    LogsView {
        id: view
        anchors.fill: parent
        controller: win.controller
        onQuitRequested: Qt.quit()
        onAboutRequested: aboutDialog.open()
    }

    menus: view.windowMenus

    AboutDialog {
        id: aboutDialog
        controller: win.controller
    }
}
