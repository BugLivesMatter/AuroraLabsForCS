import QtQuick 2.0
import Sailfish.Silica 1.0

Page {
    id: page
    objectName: "serverPage"
    allowedOrientations: Orientation.All

    function saveServerUrl() {
        taskClient.serverUrl = urlField.text.trim()
        pageStack.pop()
        taskClient.fetchTasks()
    }

    SilicaFlickable {
        objectName: "flickable"
        anchors.fill: parent
        contentHeight: content.height + Theme.paddingLarge

        Column {
            id: content
            objectName: "contentColumn"
            width: parent.width
            spacing: Theme.paddingLarge

            PageHeader {
                objectName: "pageHeader"
                title: qsTr("Сервер")
            }

            TextField {
                id: urlField
                objectName: "serverUrlField"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                label: qsTr("Адрес сервера")
                placeholderText: "http://192.168.1.10:8080"
                text: taskClient.serverUrl
                EnterKey.enabled: text.length > 0
                EnterKey.onClicked: page.saveServerUrl()
            }

            Button {
                objectName: "saveButton"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                text: qsTr("Сохранить")
                enabled: urlField.text.trim().length > 0
                onClicked: page.saveServerUrl()
            }

            Label {
                objectName: "hintLabel"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                color: palette.secondaryColor
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.WordWrap
                text: qsTr("В эмуляторе укажите http://10.0.2.2:8080, на устройстве — IP-адрес компьютера с запущенным сервером.")
            }
        }
    }
}
