pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Freesbee.UI
import Freesbee.Logs

Dialog {
    id: root

    required property LogsController controller

    title: qsTr("About Logs")

    ColumnLayout {
        width: parent.width
        spacing: 14

        RowLayout {
            Layout.fillWidth: true
            spacing: 14

            Image {
                Layout.preferredWidth: 56
                Layout.preferredHeight: 56
                source: "qrc:/qt/qml/Freesbee/Logs/assets/icons/freesbee-logs.svg"
                sourceSize: Qt.size(112, 112)
                fillMode: Image.PreserveAspectFit
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 4

                RowLayout {
                    spacing: 8

                    Text {
                        text: qsTr("Logs")
                        font.family: Theme.fontFamily
                        font.pixelSize: 18
                        font.weight: Font.Bold
                        color: Theme.textPrimary
                    }

                    Badge {
                        pill: true
                        text: "v" + root.controller.appVersion
                        colorScheme: Badge.Color.Default
                    }
                }

                Text {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: qsTr("Inspect FreeBSD system, kernel, and Freesbee desktop logs.")
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.textSm
                    color: Theme.textSecondary
                }
            }
        }

        Divider { Layout.fillWidth: true }

        GridLayout {
            Layout.fillWidth: true
            columns: 2
            columnSpacing: 12
            rowSpacing: 8

            Text {
                text: qsTr("Copyright")
                font.family: Theme.fontFamily
                font.pixelSize: Theme.textSm
                font.weight: Font.DemiBold
                color: Theme.textSecondary
            }
            Text {
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignRight
                text: qsTr("© 2026 Adjamilton Junior")
                font.family: Theme.fontFamily
                font.pixelSize: Theme.textSm
                color: Theme.textPrimary
            }

            Text {
                text: qsTr("License")
                font.family: Theme.fontFamily
                font.pixelSize: Theme.textSm
                font.weight: Font.DemiBold
                color: Theme.textSecondary
            }
            Text {
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignRight
                text: qsTr("BSD-2-Clause")
                font.family: Theme.fontFamily
                font.pixelSize: Theme.textSm
                color: Theme.textPrimary
            }

            Text {
                text: qsTr("Built with")
                font.family: Theme.fontFamily
                font.pixelSize: Theme.textSm
                font.weight: Font.DemiBold
                color: Theme.textSecondary
            }
            Text {
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignRight
                text: "FreesbeeUI · Mahina · Qt 6"
                font.family: Theme.fontFamily
                font.pixelSize: Theme.textSm
                color: Theme.textPrimary
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Item { Layout.fillWidth: true }

            Button {
                text: qsTr("GitHub")
                iconName: Icons.arrowSquareOut
                variant: Button.Variant.Ghost
                size: Button.Size.Sm
                onClicked: root.controller.openExternalUrl("https://github.com/freesbee-desktop/logs")
            }

            Button {
                text: qsTr("Close")
                variant: Button.Variant.Filled
                size: Button.Size.Sm
                onClicked: root.close()
            }
        }
    }
}
