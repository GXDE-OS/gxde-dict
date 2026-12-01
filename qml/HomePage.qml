import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Gxde

Item {
    id: root

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 10

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            QueryField {
                id: queryField
                Layout.fillWidth: true
                onQueryRequested: function(word) { root.queryWord(word) }
            }

            Button {
                text: qsTr("查询")
                Layout.preferredWidth: 90
                onClicked: queryField.submit()
            }
        }

        StackLayout {
            id: pages
            Layout.fillWidth: true
            Layout.fillHeight: true

            DailyPage { id: dailyPage }
            DictResultPage { id: dictPage }
            LoadPage { }
        }
    }

    property bool querying: false

    function queryWord(word) {
        const trimmed = word.trim()
        if (trimmed.length === 0) {
            pages.currentIndex = 0
            return
        }
        querying = true
        pages.currentIndex = 2
        dictApi.queryWord(trimmed)
    }

    Connections {
        target: dailyPage
        function onLoaded() {
            if (!root.querying && pages.currentIndex === 2) {
                pages.currentIndex = 0
            }
        }
    }

    Connections {
        target: dictApi
        function onSearchFinished() {
            root.querying = false
            pages.currentIndex = 1
        }
        function onRequestFailed() {
            if (root.querying) {
                root.querying = false
                pages.currentIndex = 0
            }
        }
    }

    Component.onCompleted: pages.currentIndex = 2
}
