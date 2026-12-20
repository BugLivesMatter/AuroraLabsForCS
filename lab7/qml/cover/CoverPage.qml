import QtQuick 2.0
import Sailfish.Silica 1.0

CoverBackground {
    id: cover
    objectName: "coverPage"

    // Модель задач, общая с главной страницей приложения
    property var tasksModel

    property int totalTasks: 0
    property int doneTasks: 0

    function refresh() {
        if (!tasksModel) {
            totalTasks = 0
            doneTasks = 0
            return
        }

        totalTasks = tasksModel.count

        var count = 0
        for (var i = 0; i < tasksModel.count; ++i) {
            if (tasksModel.get(i).done)
                count++
        }
        doneTasks = count
    }

    function nextTaskIndex() {
        if (!tasksModel)
            return -1

        for (var i = 0; i < tasksModel.count; ++i) {
            if (!tasksModel.get(i).done)
                return i
        }
        return -1
    }

    Component.onCompleted: refresh()

    // Пересчёт статистики при изменении списка задач
    Connections {
        target: cover.tasksModel
        ignoreUnknownSignals: true
        onChanged: cover.refresh()
    }

    // Элементы отображения
    Column {
        objectName: "coverInfoColumn"
        anchors {
            top: parent.top
            left: parent.left
            right: parent.right
            margins: Theme.paddingMedium
        }
        spacing: Theme.paddingSmall

        Label {
            objectName: "coverTitleLabel"
            text: qsTr("Список задач")
            font.pixelSize: Theme.fontSizeSmall
            color: Theme.highlightColor
        }

        Label {
            objectName: "coverTotalLabel"
            text: qsTr("Всего задач: %1").arg(cover.totalTasks)
            font.pixelSize: Theme.fontSizeMedium
        }

        Label {
            objectName: "coverDoneLabel"
            text: qsTr("Выполнено: %1").arg(cover.doneTasks)
            font.pixelSize: Theme.fontSizeExtraSmall
            color: Theme.secondaryColor
        }
    }

    ProgressBar {
        objectName: "coverProgressBar"
        anchors {
            left: parent.left
            right: parent.right
            verticalCenter: parent.verticalCenter
            margins: Theme.paddingMedium
        }
        label: qsTr("Готово")
        value: cover.totalTasks > 0 ? cover.doneTasks / cover.totalTasks : 0
    }

    // Элементы управления
    CoverActionList {
        objectName: "coverActionList"

        // Отметить следующую невыполненную задачу выполненной
        CoverAction {
            iconSource: "image://theme/icon-m-accept"
            onTriggered: {
                var index = cover.nextTaskIndex()
                if (index < 0)
                    return

                cover.tasksModel.setTaskDone(cover.tasksModel.get(index).id, true)
                cover.refresh()
            }
        }

        // Удалить все выполненные задачи
        CoverAction {
            iconSource: "image://theme/icon-m-delete"
            onTriggered: {
                if (!cover.tasksModel)
                    return

                cover.tasksModel.removeDone()
                cover.refresh()
            }
        }
    }
}
