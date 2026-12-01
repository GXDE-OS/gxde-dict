import QtQuick
import QtQuick.Controls.Gxde

Flickable {
    id: root

    signal loaded()

    property var data: ({})

    contentWidth: width
    contentHeight: column.implicitHeight + 16
    clip: true

    Column {
        id: column
        x: 8
        y: 8
        width: root.width - 16
        spacing: 10

        Image {
            width: column.width
            height: 200
            fillMode: Image.PreserveAspectFit
            source: root.data.image || ""
        }

        Text {
            width: column.width
            text: root.data.title
                  ? ("<b>" + root.data.title + "</b><br>" + (root.data.summary || "")
                     + "<br><font color=\"#808080\">" + (root.data.time || "") + "</font>")
                  : ""
            textFormat: Text.RichText
            wrapMode: Text.WordWrap
            color: GxdePalette.text
            font.pixelSize: 15
        }
    }

    ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

    Timer {
        interval: 100
        repeat: false
        running: true
        onTriggered: dictApi.queryDaily()
    }

    Connections {
        target: dictApi
        function onDailyFinished(result) {
            root.data = result
            root.loaded()
        }
    }
}
