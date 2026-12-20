/*******************************************************************************
**
** Copyright (C) 2022 Open Mobile Platform LLC.
** Contact: https://community.omprussia.ru/open-source
**
** This file is part of the Aurora OS Application Template project.
**
** Redistribution and use in source and binary forms,
** with or without modification, are permitted provided
** that the following conditions are met:
**
** * Redistributions of source code must retain the above copyright notice,
**   this list of conditions and the following disclaimer.
** * Redistributions in binary form must reproduce the above copyright notice,
**   this list of conditions and the following disclaimer
**   in the documentation and/or other materials provided with the distribution.
** * Neither the name of the copyright holder nor the names of its contributors
**   may be used to endorse or promote products derived from this software
**   without specific prior written permission.
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
** AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
** THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
** FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
** IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
** FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY,
** OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
** PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
** LOSS OF USE, DATA, OR PROFITS;
** OR BUSINESS INTERRUPTION)
** HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
** WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE)
** ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
** EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
**
*******************************************************************************/

import QtQuick 2.0
import Sailfish.Silica 1.0

Page {
    id: page
    objectName: "mainPage"
    allowedOrientations: Orientation.All

    // Модель задач, общая с обложкой приложения
    property var tasksModel

    Component.onCompleted: tasksModel.reload()

    Connections {
        target: taskClient
        onTasksReceived: tasksModel.applyTasks(json)
        onTasksChanged: tasksModel.reload()
        onRequestFailed: tasksModel.fail(message)
    }

    function addTask() {
        var value = taskField.text.trim()
        if (value.length === 0)
            return

        tasksModel.addTask(value)
        taskField.text = ""
    }

    function doneCount() {
        var count = 0
        for (var i = 0; i < tasksModel.count; ++i) {
            if (tasksModel.get(i).done)
                count++
        }
        return count
    }

    SilicaFlickable {
        objectName: "flickable"
        anchors.fill: parent
        contentHeight: content.height + Theme.paddingLarge

        PullDownMenu {
            objectName: "pullDownMenu"

            MenuItem {
                objectName: "refreshMenuItem"
                text: qsTr("Обновить")
                onClicked: tasksModel.reload()
            }

            MenuItem {
                objectName: "serverMenuItem"
                text: qsTr("Сервер")
                onClicked: pageStack.push(Qt.resolvedUrl("ServerPage.qml"))
            }
        }

        Column {
            id: content
            objectName: "contentColumn"
            width: parent.width
            spacing: Theme.paddingMedium

            PageHeader {
                objectName: "pageHeader"
                title: qsTr("Список задач")
            }

            TextField {
                id: taskField
                objectName: "taskField"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                label: qsTr("Задача")
                placeholderText: qsTr("Что нужно сделать?")
                EnterKey.enabled: text.length > 0
                EnterKey.onClicked: page.addTask()
            }

            Button {
                objectName: "addButton"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                text: qsTr("Добавить")
                enabled: taskField.text.trim().length > 0
                onClicked: page.addTask()
            }

            Button {
                objectName: "statsButton"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                text: qsTr("Статистика")
                onClicked: pageStack.push(Qt.resolvedUrl("StatsPage.qml"), {
                    "totalTasks": tasksModel.count,
                    "doneTasks": page.doneCount()
                })
            }

            Label {
                objectName: "tasksCountLabel"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                color: palette.secondaryColor
                font.pixelSize: Theme.fontSizeSmall
                text: qsTr("Всего задач: %1").arg(tasksModel.count)
            }

            Label {
                objectName: "syncStatusLabel"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                color: palette.secondaryColor
                font.pixelSize: Theme.fontSizeExtraSmall
                wrapMode: Text.WordWrap
                text: tasksModel.lastError.length > 0
                      ? tasksModel.lastError
                      : (tasksModel.loading
                         ? qsTr("Обмен с сервером...")
                         : qsTr("Список получен с сервера"))
            }

            Label {
                objectName: "emptyListLabel"
                visible: tasksModel.count === 0
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                horizontalAlignment: Text.AlignHCenter
                color: palette.secondaryColor
                text: qsTr("Список пуст")
            }

            Repeater {
                objectName: "tasksRepeater"
                model: tasksModel

                delegate: Row {
                    objectName: "taskRow"
                    width: content.width
                    height: Theme.itemSizeSmall

                    TextSwitch {
                        id: taskSwitch
                        objectName: "taskSwitch"
                        width: parent.width - deleteButton.width - editButton.width
                        height: Theme.itemSizeSmall
                        text: model.text
                        checked: model.done
                        automaticCheck: false
                        enabled: !tasksModel.loading
                        onClicked: tasksModel.setTaskDone(model.id, !model.done)
                    }

                    IconButton {
                        id: editButton
                        objectName: "editButton"
                        width: Theme.itemSizeMedium
                        height: Theme.itemSizeSmall
                        icon.source: "image://theme/icon-m-edit"
                        onClicked: pageStack.push(Qt.resolvedUrl("TaskPage.qml"), {
                            "tasksModel": tasksModel,
                            "taskId": model.id,
                            "taskText": model.text,
                            "taskDone": model.done
                        })
                    }

                    IconButton {
                        id: deleteButton
                        objectName: "deleteButton"
                        width: Theme.itemSizeMedium
                        height: Theme.itemSizeSmall
                        icon.source: "image://theme/icon-m-delete"
                        onClicked: tasksModel.removeTask(model.id)
                    }
                }
            }
        }
    }
}
