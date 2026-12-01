import QtQuick
import QtQuick.Window

Window {
    id: iconWindow

    width: 30
    height: 30
    flags: Qt.ToolTip | Qt.FramelessWindowHint
    color: "transparent"
    visible: false

    property string pendingText: ""
    signal iconClicked(point pos)

    function showAt(pos) {
        iconWindow.x = pos.x - 15
        iconWindow.y = Math.max(0, pos.y - 40)
        iconWindow.visible = true
    }

    function hideIcon() {
        iconWindow.visible = false
    }

    Image {
        anchors.fill: parent
        source: "qrc:/images/gxde-dict.svg"
        smooth: true
    }

    MouseArea {
        anchors.fill: parent
        onClicked: {
            iconWindow.visible = false
            iconWindow.iconClicked(Qt.point(iconWindow.x, iconWindow.y))
        }
    }
}
