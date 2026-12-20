import QtQuick 2.0
import Sailfish.Silica 1.0

Page {
    id: page
    allowedOrientations: Orientation.All

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: content.height + Theme.paddingLarge

        Column {
            id: content
            width: parent.width
            spacing: Theme.paddingMedium

            PageHeader { title: "Уведомления о задачах" }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * x
                color: palette.secondaryColor
                wrapMode: Text.Wrap
                text: "ApplicationID: " + pushApplication.applicationId
            }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * x
                color: palette.secondaryColor
                wrapMode: Text.Wrap
                textFormat: Text.PlainText
                text: pushApplication.status
            }

            Label {
                visible: pushApplication.registrationId.length > 0
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * x
                color: palette.secondaryColor
                wrapMode: Text.Wrap
                textFormat: Text.PlainText
                text: "RegistrationID: " + pushApplication.registrationId
            }

            Button {
                visible: pushApplication.canRegister
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Повторить регистрацию"
                onClicked: pushApplication.registerForPush()
            }

            Label {
                visible: taskRepeater.count === 0
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * x
                color: palette.secondaryColor
                text: "Задач пока нет"
            }

            Repeater {
                id: taskRepeater
                model: pushApplication.tasks
                delegate: Row {
                    x: Theme.horizontalPageMargin
                    width: content.width - 2 * x
                    spacing: Theme.paddingSmall

                    Switch {
                        anchors.verticalCenter: parent.verticalCenter
                        id: taskSwitch
                        checked: modelData.done
                        automaticCheck: false
                        onClicked: pushApplication.toggleTask(index)
                    }

                    Label {
                        anchors.verticalCenter: parent.verticalCenter
                        width: parent.width - taskSwitch.width - removeButton.width - 2 * parent.spacing
                        wrapMode: Text.Wrap
                        textFormat: Text.PlainText
                        text: modelData.text === modelData.title
                              ? modelData.title : modelData.title + "\n" + modelData.text
                    }

                    IconButton {
                        id: removeButton
                        anchors.verticalCenter: parent.verticalCenter
                        width: Theme.itemSizeMedium
                        icon.source: "image://theme/icon-m-delete"
                        onClicked: pushApplication.removeTask(index)
                    }
                }
            }
        }
    }
}
