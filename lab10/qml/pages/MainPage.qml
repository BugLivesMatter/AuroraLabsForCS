import QtQuick 2.0
import Sailfish.Silica 1.0
import Nemo.Notifications 1.0

Page {
    id: page
    allowedOrientations: Orientation.All

    ListModel { id: tasksModel }

    Notification {
        id: notification
        summary: "Новая задача"
        appName: "Уведомления о задачах"
    }

    Connections {
        target: pushClient
        onMessageReceived: {
            tasksModel.append({ "text": text, "done": false })
            notification.body = text
            notification.previewSummary = notification.summary
            notification.previewBody = text
            notification.publish()
        }
    }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: content.height + Theme.paddingLarge

        Column {
            id: content
            width: parent.width
            spacing: Theme.paddingMedium

            PageHeader { title: "Уведомления о задачах" }

            TextField {
                id: address
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * x
                label: "Адрес сервера"
                text: "http://10.0.2.2:8081"
                inputMethodHints: Qt.ImhUrlCharactersOnly
                enabled: !pushClient.subscribed
            }

            Button {
                anchors.horizontalCenter: parent.horizontalCenter
                text: pushClient.subscribed ? "Отключиться" : "Подписаться"
                enabled: address.text.trim().length > 0
                onClicked: {
                    if (pushClient.subscribed)
                        pushClient.unsubscribe()
                    else
                        pushClient.subscribe(address.text)
                }
            }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * x
                color: palette.secondaryColor
                wrapMode: Text.WordWrap
                text: pushClient.status
            }

            Label {
                visible: tasksModel.count === 0
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * x
                color: palette.secondaryColor
                text: "Задач пока нет"
            }

            Repeater {
                model: tasksModel
                delegate: Row {
                    width: content.width

                    TextSwitch {
                        width: parent.width - removeButton.width
                        text: model.text
                        checked: model.done
                        automaticCheck: false
                        onClicked: tasksModel.setProperty(index, "done", !model.done)
                    }

                    IconButton {
                        id: removeButton
                        width: Theme.itemSizeMedium
                        icon.source: "image://theme/icon-m-delete"
                        onClicked: tasksModel.remove(index)
                    }
                }
            }
        }
    }
}
