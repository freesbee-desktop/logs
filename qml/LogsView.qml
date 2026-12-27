pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import Freesbee.UI
import Freesbee.Logs

Item {
    id: root

    required property LogsController controller

    signal quitRequested()
    signal aboutRequested()

    readonly property color redPillBg: Theme.dark ? Qt.rgba(248 / 255, 113 / 255, 113 / 255, 0.16) : Theme.errorSubtle
    readonly property color redPillFg: Theme.dark ? "#F87171" : "#B91C1C"
    readonly property color amberPillBg: Theme.dark ? Qt.rgba(245 / 255, 196 / 255, 0, 0.18) : Qt.rgba(217 / 255, 119 / 255, 6 / 255, 0.14)
    readonly property color amberPillFg: Theme.dark ? "#FCD34D" : "#B45309"
    readonly property color cyanPillBg: Theme.dark ? Qt.rgba(56 / 255, 189 / 255, 248 / 255, 0.16) : Theme.infoSubtle
    readonly property color cyanPillFg: Theme.dark ? "#7DD3FC" : "#0369A1"
    readonly property color greenPillBg: Theme.dark ? Qt.rgba(52 / 255, 211 / 255, 153 / 255, 0.16) : Theme.successSubtle
    readonly property color greenPillFg: Theme.dark ? "#6EE7B7" : "#047857"

    function pillBgForSeverity(sev: string): color {
        if (sev === "error") return redPillBg
        if (sev === "warning") return amberPillBg
        return cyanPillBg
    }

    function pillFgForSeverity(sev: string): color {
        if (sev === "error") return redPillFg
        if (sev === "warning") return amberPillFg
        return cyanPillFg
    }

    readonly property var windowMenus: [
        {
            label: qsTr("File"),
            items: [
                {
                    label: qsTr("Open Log File…"),
                    shortcut: "Ctrl+O",
                    action: function() { openChooser.openFile(qsTr("Open Log File"), "/var/log") }
                },
                {
                    label: qsTr("Export Filtered…"),
                    shortcut: "Ctrl+E",
                    enabled: root.controller.filteredEntries.length > 0,
                    action: function() { exportChooser.saveFile(qsTr("Export Filtered Logs"), "", "freesbee-logs.log") }
                },
                { separator: true },
                {
                    label: qsTr("Refresh"),
                    shortcut: "Ctrl+R",
                    action: function() { root.controller.refresh() }
                },
                { separator: true },
                {
                    label: qsTr("Quit"),
                    shortcut: "Ctrl+Q",
                    action: function() { root.quitRequested() }
                }
            ]
        },
        {
            label: qsTr("View"),
            items: [
                {
                    label: qsTr("Important"),
                    shortcut: "Ctrl+1",
                    action: function() { root.controller.activeCategory = "important" }
                },
                {
                    label: qsTr("System"),
                    shortcut: "Ctrl+2",
                    action: function() { root.controller.activeCategory = "system" }
                },
                {
                    label: qsTr("Kernel"),
                    shortcut: "Ctrl+3",
                    action: function() { root.controller.activeCategory = "kernel" }
                },
                {
                    label: qsTr("Desktop"),
                    shortcut: "Ctrl+4",
                    action: function() { root.controller.activeCategory = "desktop" }
                },
                {
                    label: qsTr("Security & Auth"),
                    shortcut: "Ctrl+5",
                    action: function() { root.controller.activeCategory = "auth" }
                },
                {
                    label: qsTr("Services"),
                    shortcut: "Ctrl+6",
                    action: function() { root.controller.activeCategory = "services" }
                },
                { separator: true },
                {
                    label: root.controller.liveMode ? qsTr("Stop Live Mode") : qsTr("Start Live Mode"),
                    action: function() { root.controller.liveMode = !root.controller.liveMode }
                },
                {
                    label: Theme.dark ? qsTr("Light Mode") : qsTr("Dark Mode"),
                    action: function() { Theme.dark = !Theme.dark }
                }
            ]
        },
        {
            label: qsTr("Help"),
            items: [
                {
                    label: qsTr("About Logs"),
                    action: function() { root.aboutRequested() }
                }
            ]
        }
    ]

    // Keyboard shortcuts
    Shortcut { sequence: "Ctrl+1"; onActivated: root.controller.activeCategory = "important" }
    Shortcut { sequence: "Ctrl+2"; onActivated: root.controller.activeCategory = "system" }
    Shortcut { sequence: "Ctrl+3"; onActivated: root.controller.activeCategory = "kernel" }
    Shortcut { sequence: "Ctrl+4"; onActivated: root.controller.activeCategory = "desktop" }
    Shortcut { sequence: "Ctrl+5"; onActivated: root.controller.activeCategory = "auth" }
    Shortcut { sequence: "Ctrl+6"; onActivated: root.controller.activeCategory = "services" }
    Shortcut { sequence: "Ctrl+F"; onActivated: searchInput.forceActiveFocus() }
    Shortcut { sequence: "Ctrl+O"; onActivated: openChooser.openFile(qsTr("Open Log File"), "/var/log") }
    Shortcut {
        sequence: "Ctrl+E"
        onActivated: {
            if (root.controller.filteredEntries.length > 0)
                exportChooser.saveFile(qsTr("Export Filtered Logs"), "", "freesbee-logs.log")
        }
    }
    Shortcut { sequence: "Ctrl+R"; onActivated: root.controller.refresh() }
    Shortcut { sequence: "F5"; onActivated: root.controller.refresh() }
    Shortcut { sequence: "Ctrl+Q"; onActivated: root.quitRequested() }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        // ---------------------------------------------------------------- Sidebar (228px)
        Rectangle {
            Layout.preferredWidth: 228
            Layout.minimumWidth: 228
            Layout.maximumWidth: 228
            Layout.fillHeight: true
            color: Theme.panel

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 4

                Repeater {
                    model: [
                        { id: "important", label: qsTr("Important"),       icon: Icons.warning,  count: root.controller.importantCount, alertBadge: true,  locked: false },
                        { id: "system",    label: qsTr("System"),          icon: Icons.fileText, count: root.controller.systemCount,    alertBadge: false, locked: false },
                        { id: "kernel",    label: qsTr("Kernel"),          icon: Icons.cpu,      count: root.controller.kernelCount,    alertBadge: false, locked: false },
                        { id: "desktop",   label: qsTr("Desktop"),         icon: Icons.desktop,  count: root.controller.desktopCount,   alertBadge: false, locked: false },
                        { id: "auth",      label: qsTr("Security & Auth"), icon: Icons.shield,   count: root.controller.authCount,      alertBadge: false, locked: root.controller.authRestricted },
                        { id: "services",  label: qsTr("Services"),        icon: Icons.gear,     count: root.controller.servicesCount,  alertBadge: false, locked: false }
                    ]

                    delegate: Rectangle {
                        id: catItem
                        required property var modelData
                        readonly property bool selected: root.controller.activeCategory === String(modelData.id)

                        Layout.fillWidth: true
                        Layout.preferredHeight: 38
                        radius: Theme.radiusMd
                        color: selected ? Theme.primarySubtle
                             : catHover.hovered ? Theme.hover : "transparent"

                        Rectangle {
                            visible: catItem.selected
                            anchors.left: parent.left
                            anchors.verticalCenter: parent.verticalCenter
                            width: 3
                            height: 22
                            radius: 2
                            color: Theme.primary
                        }

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 12
                            anchors.rightMargin: 10
                            spacing: 9

                            Icon {
                                name: String(catItem.modelData.icon)
                                size: 15
                                color: catItem.selected ? Theme.primary : Theme.textSecondary
                            }

                            Text {
                                Layout.fillWidth: true
                                text: String(catItem.modelData.label)
                                elide: Text.ElideRight
                                font.family: Theme.fontFamily
                                font.pixelSize: 12
                                font.weight: catItem.selected ? Font.DemiBold : Font.Normal
                                color: catItem.selected ? Theme.primary : Theme.textPrimary
                            }

                            Icon {
                                visible: Boolean(catItem.modelData.locked)
                                name: Icons.lock
                                size: 12
                                color: Theme.textDisabled
                            }

                            Rectangle {
                                visible: !Boolean(catItem.modelData.locked) && Boolean(catItem.modelData.alertBadge) && Number(catItem.modelData.count) > 0
                                Layout.preferredWidth: alertCntLbl.implicitWidth + 12
                                Layout.preferredHeight: 19
                                radius: 5
                                color: root.amberPillBg

                                Text {
                                    id: alertCntLbl
                                    anchors.centerIn: parent
                                    text: String(catItem.modelData.count)
                                    font.family: Theme.fontFamilyMono
                                    font.pixelSize: 10
                                    font.weight: Font.DemiBold
                                    color: root.amberPillFg
                                }
                            }

                            Text {
                                visible: !Boolean(catItem.modelData.locked) && !(Boolean(catItem.modelData.alertBadge) && Number(catItem.modelData.count) > 0)
                                text: String(catItem.modelData.count)
                                font.family: Theme.fontFamilyMono
                                font.pixelSize: 11
                                color: Theme.textDisabled
                            }
                        }

                        HoverHandler { id: catHover; cursorShape: Qt.PointingHandCursor }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: root.controller.activeCategory = String(catItem.modelData.id)
                        }
                    }
                }

                // Opened custom file entry (when user opens a local .log file)
                Rectangle {
                    visible: root.controller.hasCustomFile
                    Layout.fillWidth: true
                    Layout.topMargin: 6
                    Layout.preferredHeight: 38
                    radius: Theme.radiusMd
                    color: root.controller.activeCategory === "file" ? Theme.primarySubtle
                         : fileHover.hovered ? Theme.hover : "transparent"

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 12
                        anchors.rightMargin: 10
                        spacing: 9

                        Icon {
                            name: Icons.fileText
                            size: 15
                            color: root.controller.activeCategory === "file" ? Theme.primary : Theme.textSecondary
                        }

                        Text {
                            Layout.fillWidth: true
                            text: root.controller.customFileName
                            textFormat: Text.PlainText
                            elide: Text.ElideRight
                            font.family: Theme.fontFamilyMono
                            font.pixelSize: 11
                            font.weight: root.controller.activeCategory === "file" ? Font.DemiBold : Font.Normal
                            color: root.controller.activeCategory === "file" ? Theme.primary : Theme.textPrimary
                        }

                        Text {
                            text: String(root.controller.customFileCount)
                            font.family: Theme.fontFamilyMono
                            font.pixelSize: 11
                            color: Theme.textDisabled
                        }
                    }

                    HoverHandler { id: fileHover; cursorShape: Qt.PointingHandCursor }
                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.controller.activeCategory = "file"
                    }
                }

                Item { Layout.fillHeight: true }

                Divider { Layout.fillWidth: true }

                // Sidebar host footer
                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.leftMargin: 4
                    Layout.rightMargin: 4
                    Layout.topMargin: 6
                    spacing: 3

                    Text {
                        Layout.fillWidth: true
                        text: root.controller.osRelease
                        textFormat: Text.PlainText
                        elide: Text.ElideRight
                        font.family: Theme.fontFamily
                        font.pixelSize: 11
                        font.weight: Font.DemiBold
                        color: Theme.textPrimary
                    }

                    Text {
                        Layout.fillWidth: true
                        text: root.controller.sourceSummary
                        textFormat: Text.PlainText
                        elide: Text.ElideRight
                        font.family: Theme.fontFamily
                        font.pixelSize: 11
                        color: Theme.textSecondary
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 6

                        Rectangle {
                            Layout.preferredWidth: 7
                            Layout.preferredHeight: 7
                            radius: 4
                            color: root.controller.liveMode ? Theme.primary : Theme.success
                        }

                        Text {
                            Layout.fillWidth: true
                            text: root.controller.liveMode
                                ? qsTr("Live refresh active (2s)")
                                : qsTr("%1 sources readable").arg(root.controller.readableSourceCount)
                            textFormat: Text.PlainText
                            elide: Text.ElideRight
                            font.family: Theme.fontFamily
                            font.pixelSize: 11
                            color: root.controller.liveMode ? Theme.primary : root.greenPillFg
                        }
                    }
                }
            }

            Rectangle {
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.right: parent.right
                width: 1
                color: Theme.border
            }
        }

        // ---------------------------------------------------------------- Right Log Workspace
        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.leftMargin: 18
            Layout.rightMargin: 18
            Layout.topMargin: 14
            Layout.bottomMargin: 14
            spacing: 10

            // Status toast banner
            Rectangle {
                visible: root.controller.statusMessage !== ""
                Layout.fillWidth: true
                Layout.preferredHeight: 34
                radius: Theme.radiusMd
                color: Theme.surface
                border.color: Theme.primary
                border.width: 1

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 12
                    anchors.rightMargin: 8
                    spacing: 8

                    Icon { name: Icons.info; size: 14; color: Theme.primary }

                    Text {
                        Layout.fillWidth: true
                        text: root.controller.statusMessage
                        textFormat: Text.PlainText
                        elide: Text.ElideRight
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.textXs
                        color: Theme.textPrimary
                    }

                    Button {
                        text: qsTr("Dismiss")
                        variant: Button.Variant.Ghost
                        size: Button.Size.Sm
                        onClicked: root.controller.clearStatusMessage()
                    }
                }
            }

            // Header bar
            RowLayout {
                Layout.fillWidth: true
                spacing: 8

                Text {
                    Layout.fillWidth: true
                    text: root.controller.activeCategoryTitle
                    textFormat: Text.PlainText
                    elide: Text.ElideRight
                    font.family: Theme.fontFamily
                    font.pixelSize: 17
                    font.weight: Font.DemiBold
                    color: Theme.textPrimary
                }

                Button {
                    text: qsTr("Live")
                    iconName: Icons.radio
                    variant: root.controller.liveMode ? Button.Variant.Filled : Button.Variant.Neutral
                    size: Button.Size.Sm
                    onClicked: root.controller.liveMode = !root.controller.liveMode
                }

                Button {
                    text: qsTr("Export")
                    iconName: Icons.downloadSimple
                    variant: Button.Variant.Neutral
                    size: Button.Size.Sm
                    enabled: root.controller.filteredEntries.length > 0
                    onClicked: exportChooser.saveFile(qsTr("Export Filtered Logs"), "", "freesbee-logs.log")
                }

                Button {
                    text: qsTr("Refresh")
                    iconName: Icons.arrowClockwise
                    variant: Button.Variant.Neutral
                    size: Button.Size.Sm
                    onClicked: root.controller.refresh()
                }
            }

            // Permission-restricted view (e.g. /var/log/auth.log 0600 root)
            Rectangle {
                visible: root.controller.activeCategoryRestricted
                Layout.fillWidth: true
                Layout.preferredHeight: 220
                radius: Theme.radiusLg
                color: Theme.surface
                border.color: Theme.border
                border.width: 1

                ColumnLayout {
                    anchors.centerIn: parent
                    width: Math.min(parent.width - 48, 520)
                    spacing: 10

                    Icon {
                        Layout.alignment: Qt.AlignHCenter
                        name: Icons.lock
                        size: 34
                        color: Theme.textDisabled
                    }

                    Text {
                        Layout.fillWidth: true
                        horizontalAlignment: Text.AlignHCenter
                        text: qsTr("Permission Required for %1").arg(root.controller.activeCategoryTitle)
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.textLg
                        font.weight: Font.DemiBold
                        color: Theme.textPrimary
                    }

                    Text {
                        Layout.fillWidth: true
                        horizontalAlignment: Text.AlignHCenter
                        wrapMode: Text.WordWrap
                        text: root.controller.activeCategoryRestrictionNote
                        textFormat: Text.PlainText
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.textSm
                        color: Theme.textSecondary
                    }

                    Button {
                        Layout.alignment: Qt.AlignHCenter
                        text: qsTr("Open Log File…")
                        iconName: Icons.fileText
                        variant: Button.Variant.Neutral
                        size: Button.Size.Sm
                        onClicked: openChooser.openFile(qsTr("Open Log File"), "/var/log")
                    }
                }
            }

            Item {
                visible: root.controller.activeCategoryRestricted
                Layout.fillHeight: true
            }

            // One of a category's files is root-only: the others still show,
            // and this says which one is missing.
            RowLayout {
                visible: !root.controller.activeCategoryRestricted
                         && root.controller.activeCategoryRestrictionNote !== ""
                Layout.fillWidth: true
                spacing: 8

                Icon {
                    name: Icons.lock
                    size: 14
                    color: Theme.textSecondary
                }

                Text {
                    Layout.fillWidth: true
                    text: root.controller.activeCategoryRestrictionNote
                    textFormat: Text.PlainText
                    wrapMode: Text.WordWrap
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.textSm
                    color: Theme.textSecondary
                }
            }

            // Search + severity pills bar
            RowLayout {
                visible: !root.controller.activeCategoryRestricted
                Layout.fillWidth: true
                spacing: 8

                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 32
                    radius: Theme.radiusMd
                    color: Theme.surface
                    border.color: searchInput.activeFocus ? Theme.primary : Theme.border
                    border.width: 1

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 10
                        anchors.rightMargin: 10
                        spacing: 6

                        Icon { name: Icons.magnifyingGlass; size: 14; color: Theme.textDisabled }

                        TextInput {
                            id: searchInput
                            Layout.fillWidth: true
                            color: Theme.textPrimary
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.textSm
                            clip: true
                            selectByMouse: true
                            onTextChanged: root.controller.searchQuery = text

                            Text {
                                anchors.fill: parent
                                verticalAlignment: Text.AlignVCenter
                                visible: searchInput.text.length === 0
                                text: qsTr("Search messages, service, or PID…")
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.textSm
                                color: Theme.textDisabled
                            }
                        }
                    }
                }

                Repeater {
                    model: [
                        { id: "all",     label: qsTr("All") },
                        { id: "error",   label: root.controller.activeErrorCount > 0 ? qsTr("Errors %1").arg(root.controller.activeErrorCount) : qsTr("Errors") },
                        { id: "warning", label: root.controller.activeWarningCount > 0 ? qsTr("Warnings %1").arg(root.controller.activeWarningCount) : qsTr("Warnings") },
                        { id: "info",    label: qsTr("Info") }
                    ]

                    delegate: Rectangle {
                        id: sevPill
                        required property var modelData
                        readonly property bool active: root.controller.severityFilter === String(modelData.id)

                        Layout.preferredWidth: sevLbl.implicitWidth + 16
                        Layout.preferredHeight: 28
                        radius: Theme.radiusSm
                        color: active ? Theme.primarySubtle : (sevHover.hovered ? Theme.hover : Theme.surface)
                        border.color: active ? Theme.primary : Theme.border
                        border.width: 1

                        Text {
                            id: sevLbl
                            anchors.centerIn: parent
                            text: String(sevPill.modelData.label)
                            font.family: Theme.fontFamily
                            font.pixelSize: 11
                            font.weight: sevPill.active ? Font.DemiBold : Font.Normal
                            color: sevPill.active ? Theme.primary : Theme.textSecondary
                        }

                        HoverHandler { id: sevHover; cursorShape: Qt.PointingHandCursor }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: root.controller.severityFilter = String(sevPill.modelData.id)
                        }
                    }
                }
            }

            // Virtualized Log Entries List
            Rectangle {
                visible: !root.controller.activeCategoryRestricted
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: Theme.radiusLg
                color: Theme.surface
                border.color: Theme.border
                border.width: 1
                clip: true

                ListView {
                    id: logList
                    anchors.fill: parent
                    anchors.topMargin: 4
                    anchors.bottomMargin: 4
                    clip: true
                    model: root.controller.filteredEntries
                    boundsBehavior: Flickable.StopAtBounds

                    // A refresh replaces the whole list, which would send the
                    // view back to the top. Scrolled down, it stays on the
                    // line it showed at the top; at the top, new lines show.
                    property real anchorId: -1
                    property real anchorOffset: 0

                    Connections {
                        target: root.controller
                        function onEntriesAboutToRefresh() {
                            logList.anchorId = -1
                            if (logList.contentY - logList.originY < 1)
                                return
                            const idx = logList.indexAt(logList.width / 2, logList.contentY + 1)
                            const item = logList.itemAtIndex(idx)
                            if (idx < 0 || !item)
                                return
                            logList.anchorId = Number(logList.model[idx].id)
                            logList.anchorOffset = logList.contentY - item.y
                        }
                        function onFilterChanged() {
                            if (logList.anchorId >= 0)
                                Qt.callLater(logList.restoreAnchor)
                        }
                    }

                    function restoreAnchor() {
                        const idx = root.controller.indexOfEntry(anchorId)
                        anchorId = -1
                        if (idx < 0)
                            return
                        positionViewAtIndex(idx, ListView.Beginning)
                        contentY += anchorOffset
                    }

                    delegate: Item {
                        id: logRow
                        required property var modelData
                        readonly property bool selected: Number(modelData.id) === root.controller.selectedEntryId
                        readonly property string sev: String(modelData.severityKey)

                        width: logList.width
                        height: 40

                        Rectangle {
                            anchors.fill: parent
                            anchors.leftMargin: 6
                            anchors.rightMargin: 6
                            anchors.topMargin: 1
                            anchors.bottomMargin: 1
                            radius: Theme.radiusSm
                            color: logRow.selected ? Theme.primarySubtle
                                 : rowHover.hovered ? Theme.hover : "transparent"
                            border.color: logRow.selected ? Theme.primary : "transparent"
                            border.width: logRow.selected ? 1 : 0
                        }

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 14
                            anchors.rightMargin: 14
                            spacing: 10

                            Rectangle {
                                Layout.minimumWidth: 42
                                Layout.preferredWidth: 42
                                Layout.maximumWidth: 42
                                Layout.preferredHeight: 19
                                radius: 4
                                color: root.pillBgForSeverity(logRow.sev)

                                Text {
                                    anchors.centerIn: parent
                                    text: String(logRow.modelData.severityShort)
                                    font.family: Theme.fontFamilyMono
                                    font.pixelSize: 10
                                    font.weight: Font.Bold
                                    color: root.pillFgForSeverity(logRow.sev)
                                }
                            }

                            Text {
                                Layout.minimumWidth: 112
                                Layout.preferredWidth: 112
                                Layout.maximumWidth: 112
                                text: String(logRow.modelData.timestamp)
                                textFormat: Text.PlainText
                                elide: Text.ElideRight
                                font.family: Theme.fontFamilyMono
                                font.pixelSize: 11
                                color: Theme.textDisabled
                            }

                            Text {
                                Layout.minimumWidth: 116
                                Layout.preferredWidth: 116
                                Layout.maximumWidth: 116
                                text: String(logRow.modelData.service)
                                textFormat: Text.PlainText
                                elide: Text.ElideRight
                                font.family: Theme.fontFamilyMono
                                font.pixelSize: 11
                                font.weight: Font.DemiBold
                                color: root.pillFgForSeverity(logRow.sev)
                            }

                            Text {
                                Layout.fillWidth: true
                                text: String(logRow.modelData.message)
                                textFormat: Text.PlainText
                                elide: Text.ElideRight
                                font.family: Theme.fontFamilyMono
                                font.pixelSize: 11
                                color: Theme.textPrimary
                            }
                        }

                        Divider {
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.leftMargin: 14
                            anchors.rightMargin: 14
                            anchors.bottom: parent.bottom
                        }

                        HoverHandler { id: rowHover; cursorShape: Qt.PointingHandCursor }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: root.controller.selectEntry(Number(logRow.modelData.id))
                        }
                    }

                    Text {
                        anchors.centerIn: parent
                        visible: logList.count === 0
                        text: qsTr("No log entries match the current filter.")
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.textSm
                        color: Theme.textDisabled
                    }
                }
            }

            // Bottom Selected Entry Details Card
            Rectangle {
                id: detailCard
                visible: !root.controller.activeCategoryRestricted && root.controller.hasSelection
                Layout.fillWidth: true
                Layout.preferredHeight: 130
                radius: Theme.radiusLg
                color: Theme.surface
                border.color: Theme.border
                border.width: 1
                clip: true

                readonly property var entry: root.controller.selectedEntry

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 12
                    spacing: 8

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        Text {
                            text: qsTr("Entry Details")
                            font.family: Theme.fontFamily
                            font.pixelSize: 13
                            font.weight: Font.DemiBold
                            color: Theme.textPrimary
                        }

                        Rectangle {
                            Layout.preferredWidth: detSevLbl.implicitWidth + 12
                            Layout.preferredHeight: 19
                            radius: 4
                            color: root.pillBgForSeverity(String(detailCard.entry.severityKey ?? "info"))

                            Text {
                                id: detSevLbl
                                anchors.centerIn: parent
                                text: String(detailCard.entry.severityFull ?? "INFO")
                                font.family: Theme.fontFamilyMono
                                font.pixelSize: 10
                                font.weight: Font.Bold
                                color: root.pillFgForSeverity(String(detailCard.entry.severityKey ?? "info"))
                            }
                        }

                        Text {
                            Layout.fillWidth: true
                            text: String(detailCard.entry.metaSummary ?? "")
                            textFormat: Text.PlainText
                            elide: Text.ElideRight
                            font.family: Theme.fontFamily
                            font.pixelSize: 11
                            color: Theme.textSecondary
                        }

                        Button {
                            text: qsTr("Copy Entry")
                            iconName: Icons.copy
                            variant: Button.Variant.Neutral
                            size: Button.Size.Sm
                            onClicked: root.controller.copySelectedEntry()
                        }
                    }

                    Divider { Layout.fillWidth: true }

                    Flickable {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        contentWidth: width
                        contentHeight: detTextCol.implicitHeight
                        boundsBehavior: Flickable.StopAtBounds

                        ColumnLayout {
                            id: detTextCol
                            width: parent.width
                            spacing: 4

                            Text {
                                Layout.fillWidth: true
                                wrapMode: Text.WrapAnywhere
                                text: String(detailCard.entry.rawLine ?? "")
                                textFormat: Text.PlainText
                                font.family: Theme.fontFamilyMono
                                font.pixelSize: 12
                                color: Theme.textPrimary
                            }

                            Text {
                                visible: String(detailCard.entry.detailNote ?? "") !== ""
                                Layout.fillWidth: true
                                wrapMode: Text.WordWrap
                                text: String(detailCard.entry.detailNote ?? "")
                                textFormat: Text.PlainText
                                font.family: Theme.fontFamily
                                font.pixelSize: 11
                                color: Theme.textSecondary
                            }
                        }
                    }
                }
            }
        }
    }

    // Drag-and-drop support for local .log files
    DropArea {
        id: dropArea
        anchors.fill: parent
        keys: ["text/uri-list"]
        onDropped: (drop) => {
            if (drop.hasUrls && drop.urls.length > 0)
                root.controller.openCustomFile(String(drop.urls[0]))
        }
    }

    Rectangle {
        visible: dropArea.containsDrag
        anchors.fill: parent
        color: Qt.rgba(15 / 255, 23 / 255, 34 / 255, 0.72)
        border.color: Theme.primary
        border.width: 3

        Text {
            anchors.centerIn: parent
            text: qsTr("Drop a log file to inspect")
            font.family: Theme.fontFamily
            font.pixelSize: 20
            font.weight: Font.Bold
            color: Theme.primary
        }
    }

    FileChooser {
        id: openChooser
        onAccepted: (path) => root.controller.openCustomFile(path)
    }

    FileChooser {
        id: exportChooser
        onAccepted: (path) => root.controller.exportFiltered(path)
    }
}
