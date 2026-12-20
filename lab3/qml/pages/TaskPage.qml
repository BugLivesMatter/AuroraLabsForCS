import QtQuick 2.0
import Sailfish.Silica 1.0

Page {
    id: page
    objectName: "taskPage"
    allowedOrientations: Orientation.All

    // Данные, переданные с главной страницы
    property var tasksModel
    property int taskIndex: -1
    property string taskText: ""
    property bool taskDone: false

    function saveTask() {
        if (taskIndex < 0 || tasksModel === undefined)
            return

        tasksModel.setProperty(taskIndex, "text", taskField.text.trim())
        tasksModel.setProperty(taskIndex, "done", doneSwitch.checked)
        pageStack.pop()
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
                title: qsTr("Редактирование задачи")
            }

            TextField {
                id: taskField
                objectName: "taskField"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                label: qsTr("Задача")
                text: page.taskText
                EnterKey.enabled: text.length > 0
                EnterKey.onClicked: page.saveTask()
            }

            TextSwitch {
                id: doneSwitch
                objectName: "doneSwitch"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                text: qsTr("Выполнено")
                checked: page.taskDone
            }

            Button {
                objectName: "saveButton"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                text: qsTr("Сохранить")
                enabled: taskField.text.trim().length > 0
                onClicked: page.saveTask()
            }
        }
    }
}
