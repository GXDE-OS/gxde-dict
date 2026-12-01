import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Gxde

Flickable {
    id: root

    property var result: ({})

    contentWidth: width
    contentHeight: column.implicitHeight + 16
    clip: true

    function show(data) {
        root.result = data
    }

    function audioSource(state) {
        return "qrc:/images/audio-" + (GxdeTheme.isDark ? "dark" : "light") + "-" + state + ".svg"
    }

    Column {
        id: column
        x: 8
        y: 8
        width: root.width - 16
        spacing: 8

        Label {
            width: column.width
            text: root.result.word || ""
            font.pixelSize: 25
            font.bold: true
            color: GxdePalette.accent
        }

        RowLayout {
            spacing: 12

            Label {
                text: qsTr("英") + "  [" + (root.result.uk || "") + "]"
                visible: (root.result.uk || "").length > 0
                color: GxdePalette.text
            }
            ImageButton {
                Layout.preferredWidth: 22
                Layout.preferredHeight: 22
                visible: (root.result.uk || "").length > 0
                normalSource: root.audioSource("normal")
                hoverSource: root.audioSource("hover")
                pressSource: root.audioSource("press")
                onClicked: systemBridge.playAudio(root.result.word || "", 1)
            }

            Label {
                text: qsTr("美") + "  [" + (root.result.us || "") + "]"
                visible: (root.result.us || "").length > 0
                color: GxdePalette.text
            }
            ImageButton {
                Layout.preferredWidth: 22
                Layout.preferredHeight: 22
                visible: (root.result.us || "").length > 0
                normalSource: root.audioSource("normal")
                hoverSource: root.audioSource("hover")
                pressSource: root.audioSource("press")
                onClicked: systemBridge.playAudio(root.result.word || "", 2)
            }
        }

        TextEdit {
            width: column.width
            text: root.result.basicHtml || ""
            textFormat: TextEdit.RichText
            readOnly: true
            selectByMouse: true
            wrapMode: TextEdit.WordWrap
            padding: 0
            color: GxdePalette.text
            font.pixelSize: 16
        }
    }

    ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

    Connections {
        target: dictApi
        function onSearchFinished(data) { root.show(data) }
    }
}
