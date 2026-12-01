import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Gxde

GXMainWindow {
    id: window

    width: 550 + frameMarginLeft + frameMarginRight
    height: 428 + frameMarginTop + frameMarginBottom
    visible: true
    title: qsTr("GXDE 词典")

    titlebar.iconName: "gxde-dict"
    titlebar.maximizeButton.visible: false
    titlebar.separatorVisible: true

    titlebar.customAlignment: Qt.AlignVCenter
    titlebar.customItem: RowLayout {
        spacing: 6

        GXThemeIcon {
            Layout.leftMargin: 4
            Layout.preferredWidth: 22
            Layout.preferredHeight: 22
            name: window.titlebar.iconName
        }

        TabBar {
            id: mainTabs
            Layout.preferredWidth: 200

            TabButton {
                width: 100
                text: qsTr("词典")
            }
            TabButton {
                width: 100
                text: qsTr("翻译")
            }
        }
    }

    titlebar.menu: Menu {
        MenuItem {
            text: qsTr("暗色主题")
            checkable: true
            checked: GxdeTheme.isDark
            onToggled: {
                GxdeTheme.isDark = checked
                systemBridge.darkTheme = checked
            }
        }
        MenuSeparator { }
        MenuItem {
            text: qsTr("划词翻译")
            checkable: true
            checked: systemBridge.wordingEnabled
            onToggled: systemBridge.wordingEnabled = checked
        }
        MenuItem {
            text: qsTr("托盘显示")
            checkable: true
            checked: systemBridge.trayEnabled
            onToggled: systemBridge.trayEnabled = checked
        }
    }

    aboutDialog.productName: qsTr("GXDE 词典")
    aboutDialog.productIconName: "gxde-dict"
    aboutDialog.version: "1.0.4"
    aboutDialog.description: qsTr("使用有道词典 API 与 GXDE 本地服务，基于 GXTK7 构建。")

    StackLayout {
        anchors.fill: parent
        currentIndex: mainTabs.currentIndex

        HomePage { id: homePage }
        TransPage { id: transPage }
    }

    Shortcut {
        sequence: "Ctrl+Tab"
        onActivated: mainTabs.setCurrentIndex((mainTabs.currentIndex + 1) % mainTabs.count)
    }

    PopupIcon { id: popupIcon }
    PopupResult { id: popupResult }

    function pointInside(win, x, y) {
        return win.visible && x >= win.x && x <= win.x + win.width
                && y >= win.y && y <= win.y + win.height
    }

    Connections {
        target: popupIcon
        function onIconClicked(pos) {
            popupResult.showAt(pos, popupIcon.pendingText)
        }
    }

    Connections {
        target: systemBridge
        function onWordingSelected(text, pos) {
            popupIcon.pendingText = text
            popupIcon.showAt(pos)
        }
        function onGlobalButtonPressed(x, y) {
            if (!window.pointInside(popupIcon, x, y) && !window.pointInside(popupResult, x, y)) {
                popupIcon.hideIcon()
                popupResult.hideResult()
            }
        }
        function onOpenRequested() {
            window.visible = !window.visible
            if (window.visible) {
                window.requestActivate()
            }
        }
        function onQuitRequested() {
            Qt.callLater(function() { Qt.quit() })
        }
    }

    onClosing: (close) => {
        if (systemBridge.trayEnabled) {
            close.accepted = false
            window.hide()
        }
    }

    Component.onCompleted: {
        minimumWidth = width
        maximumWidth = width
        minimumHeight = height
        maximumHeight = height
        GxdeTheme.isDark = systemBridge.darkTheme
    }
}
