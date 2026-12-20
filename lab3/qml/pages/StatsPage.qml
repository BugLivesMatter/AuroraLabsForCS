import QtQuick 2.0
import Sailfish.Silica 1.0

Page {
    id: page
    objectName: "statsPage"
    allowedOrientations: Orientation.All

    // Данные, переданные с главной страницы
    property int totalTasks: 0
    property int doneTasks: 0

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
                title: qsTr("Статистика")
            }

            Label {
                objectName: "totalLabel"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                text: qsTr("Всего задач: %1").arg(page.totalTasks)
            }

            Label {
                objectName: "doneLabel"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                text: qsTr("Выполнено: %1").arg(page.doneTasks)
            }

            Label {
                objectName: "leftLabel"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                text: qsTr("Осталось: %1").arg(page.totalTasks - page.doneTasks)
            }

            ProgressBar {
                objectName: "progressBar"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                label: qsTr("Готово")
                value: page.totalTasks > 0 ? page.doneTasks / page.totalTasks : 0
            }

            Label {
                objectName: "percentLabel"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                horizontalAlignment: Text.AlignHCenter
                color: palette.secondaryColor
                text: page.totalTasks > 0
                      ? qsTr("Выполнено %1%").arg(Math.round(page.doneTasks * 100 / page.totalTasks))
                      : qsTr("Нет задач")
            }
        }
    }
}
