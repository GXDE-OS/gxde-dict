import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Gxde

ColumnLayout {
    id: root

    Layout.fillWidth: true
    Layout.fillHeight: true
    Layout.margins: 12
    spacing: 10

    property var languageCodes: ["Auto", "zh", "zh-TW", "yue", "en", "ja", "ko", "fr", "ru", "es"]

    TextArea {
        id: sourceEdit
        Layout.fillWidth: true
        Layout.fillHeight: true
        placeholderText: qsTr("输入要翻译的文本")
        wrapMode: TextEdit.WrapAnywhere
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 8

        ComboBox {
            id: languageBox
            Layout.preferredWidth: 150
            model: ["Auto", "简体中文", "繁體中文", "粵語", "English", "日本語", "한국어", "Français", "Русский", "Español"]
        }

        Button {
            text: qsTr("翻译")
            Layout.preferredWidth: 130
            onClicked: root.translate()
        }
    }

    TextArea {
        id: resultEdit
        Layout.fillWidth: true
        Layout.fillHeight: true
        readOnly: true
        placeholderText: qsTr("翻译结果")
    }

    function translate() {
        const text = sourceEdit.text.trim()
        if (text.length === 0) {
            return
        }
        resultEdit.text = ""
        dictApi.translate(text, languageCodes[languageBox.currentIndex])
    }

    Connections {
        target: sourceEdit
        function onTextChanged() { resultEdit.text = "" }
    }

    Connections {
        target: dictApi
        function onTranslateFinished(text) {
            resultEdit.text = text.length > 0 ? text : qsTr("翻译服务不可用，请确认 gxde-daemon 已安装。")
        }
        function onRequestFailed(message) { resultEdit.text = message }
    }

    Shortcut {
        sequence: "Ctrl+Return"
        onActivated: root.translate()
    }
}
