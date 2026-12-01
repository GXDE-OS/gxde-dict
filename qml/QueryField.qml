import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Gxde

TextField {
    id: field

    leftPadding: 32
    rightPadding: 32
    placeholderText: qsTr("输入单词并回车查询")

    signal queryRequested(string word)

    property var suggestions: []
    property bool suppressSuggest: false

    function submit() {
        const value = field.text.trim()
        if (value.length === 0) {
            return
        }
        suggestPopup.close()
        field.queryRequested(value)
    }

    function acceptSuggestion(index) {
        if (index < 0 || index >= field.suggestions.length) {
            return
        }
        const word = String(field.suggestions[index]).split("|")[0].trim()
        field.suppressSuggest = true
        field.text = word
        field.suppressSuggest = false
        suggestPopup.close()
        field.queryRequested(word)
    }

    Image {
        anchors.left: parent.left
        anchors.leftMargin: 9
        anchors.verticalCenter: parent.verticalCenter
        width: 16
        height: 16
        source: GxdeTheme.isDark ? "qrc:/images/search_dark.svg" : "qrc:/images/search_light.svg"
    }

    ImageButton {
        anchors.right: parent.right
        anchors.rightMargin: 6
        anchors.verticalCenter: parent.verticalCenter
        width: 18
        height: 18
        normalSource: "qrc:/images/close_normal.svg"
        hoverSource: "qrc:/images/close_hover.svg"
        pressSource: "qrc:/images/close_press.svg"
        visible: field.text.length > 0
        onClicked: {
            field.text = ""
            field.forceActiveFocus()
        }
    }

    Popup {
        id: suggestPopup
        x: 0
        y: field.height + 2
        width: field.width
        height: Math.min(field.suggestions.length * 35 + 8, 150)
        padding: 0
        modal: false
        focus: false
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutsideParent

        ListView {
            id: suggestView
            anchors.fill: parent
            clip: true
            model: field.suggestions
            currentIndex: -1

            delegate: ItemDelegate {
                width: suggestView.width
                height: 35
                text: modelData
                highlighted: suggestView.currentIndex === index
                onClicked: field.acceptSuggestion(index)
            }
        }
    }

    onTextChanged: {
        if (field.suppressSuggest) {
            return
        }
        const value = field.text.trim()
        if (value.length > 0) {
            dictApi.suggest(value)
        } else {
            field.suggestions = []
            suggestPopup.close()
        }
    }

    onAccepted: {
        if (suggestPopup.visible && suggestView.currentIndex >= 0) {
            field.acceptSuggestion(suggestView.currentIndex)
        } else {
            field.submit()
        }
    }

    Keys.onUpPressed: {
        if (suggestPopup.visible) {
            suggestView.decrementCurrentIndex()
        }
    }

    Keys.onDownPressed: {
        if (suggestPopup.visible) {
            suggestView.incrementCurrentIndex()
        } else if (field.suggestions.length > 0) {
            suggestPopup.open()
        }
    }

    Keys.onEscapePressed: suggestPopup.close()

    Connections {
        target: dictApi
        function onSuggestFinished(list) {
            field.suggestions = list
            if (list.length > 0) {
                suggestPopup.open()
            } else {
                suggestPopup.close()
            }
        }
    }
}
