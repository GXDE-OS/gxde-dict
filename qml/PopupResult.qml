import QtQuick
import QtQuick.Layouts
import QtQuick.Window
import QtQuick.Controls.Gxde

Window {
    id: resultWindow

    width: 300
    height: 200
    flags: Qt.ToolTip | Qt.FramelessWindowHint
    color: "transparent"
    visible: false

    function speakSource(state) {
        return "qrc:/images/audio-" + (GxdeTheme.isDark ? "dark" : "light") + "-" + state + ".svg"
    }

    function showAt(pos, text) {
        resultWindow.x = Math.min(pos.x, screen ? screen.width - width : pos.x)
        resultWindow.y = pos.y
        resultWindow.visible = true
        queryLabel.visible = true
        queryLabel.text = text
        resultLabel.text = ""

        if (text.split(" ").length - 1 > 2) {
            dictApi.translate(text, systemBridge.systemLanguage)
        } else {
            dictApi.queryWord(text)
        }
    }

    function hideResult() {
        resultWindow.visible = false
    }

    Rectangle {
        anchors.fill: parent
        radius: 8
        color: GxdePalette.window
        border.color: GxdePalette.frameBorder
        border.width: 1
        clip: true

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 12
            spacing: 8

            RowLayout {
                Layout.fillWidth: true
                spacing: 6

                Text {
                    id: queryLabel
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    color: GxdePalette.text
                    font.pixelSize: 14
                }
                ImageButton {
                    Layout.preferredWidth: 20
                    Layout.preferredHeight: 20
                    normalSource: resultWindow.speakSource("normal")
                    hoverSource: resultWindow.speakSource("hover")
                    pressSource: resultWindow.speakSource("press")
                    onClicked: dictApi.speak(queryLabel.text)
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 6

                Text {
                    id: resultLabel
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    color: GxdePalette.text
                    font.pixelSize: 14
                }
                ImageButton {
                    Layout.preferredWidth: 20
                    Layout.preferredHeight: 20
                    normalSource: resultWindow.speakSource("normal")
                    hoverSource: resultWindow.speakSource("hover")
                    pressSource: resultWindow.speakSource("press")
                    onClicked: dictApi.speak(resultLabel.text)
                }
            }
        }
    }

    Connections {
        target: dictApi
        function onSearchFinished(result) {
            if (!resultWindow.visible) {
                return
            }
            queryLabel.visible = true
            queryLabel.text = result.word || ""
            resultLabel.text = (result.basic || []).join("\n")
        }
        function onTranslateFinished(text) {
            if (!resultWindow.visible) {
                return
            }
            queryLabel.visible = false
            resultLabel.text = text
        }
    }
}
