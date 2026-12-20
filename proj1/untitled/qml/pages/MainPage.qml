import QtQuick 2.0
import Sailfish.Silica 1.0
import QtMultimedia 5.0

Page {
    id: page
    objectName: "mainPage"
    allowedOrientations: Orientation.All

    property string playbackError: ""

    onStatusChanged: {
        if (status === PageStatus.Deactivating || status === PageStatus.Inactive)
            player.stop()
    }

    function sameSource(fileUrl) {
        return String(player.source) === String(fileUrl)
    }

    function isPlaying(fileUrl) {
        return sameSource(fileUrl)
                && player.playbackState === MediaPlayer.PlayingState
    }

    function playRecording(fileUrl) {
        if (recorder.state !== "stopped") {
            playbackError = qsTr("Сначала остановите запись")
            return
        }

        playbackError = ""

        if (sameSource(fileUrl)) {
            if (player.playbackState === MediaPlayer.PlayingState) {
                player.pause()
                return
            }
            if (player.playbackState === MediaPlayer.PausedState) {
                player.play()
                return
            }
        }

        player.stop()
        player.source = fileUrl
        player.play()
    }

    MediaPlayer {
        id: player
        volume: 1.0
        onError: page.playbackError = errorString.length > 0
                              ? errorString
                              : qsTr("Не удалось воспроизвести запись")
    }

    RemorsePopup {
        id: remorse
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
                title: qsTr("Диктофон")

                extraContent.children: [
                    Row {
                        anchors {
                            right: parent.right
                            verticalCenter: parent.verticalCenter
                        }
                        spacing: Theme.paddingSmall

                        IconButton {
                            objectName: "refreshButton"
                            icon {
                                source: "image://theme/icon-m-refresh"
                                sourceSize { width: Theme.iconSizeMedium; height: Theme.iconSizeMedium }
                            }

                            onClicked: recorder.refresh()
                        }

                        IconButton {
                            objectName: "aboutButton"
                            icon {
                                source: "image://theme/icon-m-about"
                                sourceSize { width: Theme.iconSizeMedium; height: Theme.iconSizeMedium }
                            }

                            onClicked: pageStack.push(Qt.resolvedUrl("AboutPage.qml"))
                        }
                    }
                ]
            }

            Item {
                objectName: "timerArea"
                width: parent.width
                height: timerColumn.height + Theme.paddingLarge

                Column {
                    id: timerColumn
                    anchors.centerIn: parent
                    spacing: Theme.paddingSmall

                    Label {
                        objectName: "timerLabel"
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: recorder.elapsedText
                        font.pixelSize: Theme.fontSizeHuge
                        color: recorder.state === "stopped"
                               ? Theme.primaryColor
                               : Theme.highlightColor
                    }

                    Label {
                        objectName: "stateLabel"
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: recorder.stateText
                        font.pixelSize: Theme.fontSizeSmall
                        color: recorder.state === "recording"
                               ? Theme.highlightColor
                               : Theme.secondaryColor
                    }
                }
            }

            Label {
                objectName: "errorLabel"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                visible: recorder.lastError.length > 0
                text: recorder.lastError
                color: "#ff5252"
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
            }

            Row {
                objectName: "controlRow"
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: Theme.paddingLarge

                Item {
                    // Симметричный отступ, чтобы кнопка записи оставалась по центру.
                    width: pauseButton.width
                    height: 1
                }

                Item {
                    id: recordButton
                    objectName: "recordButton"
                    width: Theme.itemSizeExtraLarge
                    height: width

                    Rectangle {
                        id: recordCircle
                        anchors.fill: parent
                        radius: width / 2
                        color: recorder.state === "stopped"
                               ? Theme.highlightColor
                               : "#d32f2f"
                        scale: recordArea.pressed ? 0.94 : 1.0

                        Behavior on color { ColorAnimation { duration: 150 } }
                        Behavior on scale { NumberAnimation { duration: 100 } }

                        Rectangle {
                            anchors.centerIn: parent
                            width: recorder.state === "stopped"
                                   ? parent.width * 0.38
                                   : parent.width * 0.32
                            height: width
                            radius: recorder.state === "stopped"
                                    ? width / 2
                                    : Theme.paddingSmall / 2
                            color: "white"

                            Behavior on radius { NumberAnimation { duration: 150 } }
                        }
                    }

                    MouseArea {
                        id: recordArea
                        objectName: "recordButtonArea"
                        anchors.fill: parent

                        onClicked: {
                            if (recorder.state === "stopped") {
                                player.stop()
                                playbackError = ""
                                recorder.start()
                            } else {
                                recorder.stop()
                            }
                        }
                    }
                }

                IconButton {
                    id: pauseButton
                    objectName: "pauseButton"
                    width: Theme.iconSizeLarge
                    height: Theme.iconSizeLarge
                    opacity: recorder.state === "stopped" ? 0.0 : 1.0
                    enabled: recorder.state !== "stopped"

                    icon {
                        source: recorder.state === "paused"
                                ? "image://theme/icon-m-play"
                                : "image://theme/icon-m-pause"
                        width: Theme.iconSizeLarge
                        height: Theme.iconSizeLarge
                    }

                    Behavior on opacity { NumberAnimation { duration: 150 } }

                    onClicked: {
                        if (recorder.state === "paused")
                            recorder.resume()
                        else
                            recorder.pause()
                    }
                }
            }

            Label {
                objectName: "controlHint"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                text: recorder.state === "stopped"
                      ? qsTr("Нажмите на кнопку, чтобы начать запись")
                      : qsTr("Нажмите на кнопку, чтобы остановить и сохранить")
                color: Theme.secondaryColor
                font.pixelSize: Theme.fontSizeExtraSmall
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
            }

            Label {
                objectName: "storageLabel"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                text: qsTr("Записи сохраняются в %1").arg(recorder.storagePath)
                color: Theme.secondaryColor
                font.pixelSize: Theme.fontSizeExtraSmall
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
            }

            Label {
                objectName: "playbackErrorLabel"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                visible: playbackError.length > 0
                text: playbackError
                color: "#ff5252"
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
            }

            SectionHeader {
                objectName: "recordingsHeader"
                text: qsTr("Сохранённые записи (%1)").arg(recorder.recordings.length)
            }

            Label {
                objectName: "emptyLabel"
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                visible: recorder.recordings.length === 0
                text: qsTr("Пока нет сохранённых записей.\nНажмите «Начать запись».")
                color: Theme.secondaryColor
                font.pixelSize: Theme.fontSizeSmall
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
            }

            Repeater {
                objectName: "recordingsRepeater"
                model: recorder.recordings

                delegate: ListItem {
                    id: recordingItem
                    objectName: "recordingItem"
                    width: content.width
                    contentHeight: Theme.itemSizeLarge

                    property string filePath: modelData.filePath
                    property string fileUrl: modelData.fileUrl

                    Row {
                        id: itemRow
                        x: Theme.horizontalPageMargin
                        width: parent.width - 2 * Theme.horizontalPageMargin
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: Theme.paddingMedium

                        IconButton {
                            id: playButton
                            objectName: "playButton"
                            anchors.verticalCenter: parent.verticalCenter
                            enabled: recorder.state === "stopped"

                            icon {
                                source: page.isPlaying(recordingItem.fileUrl)
                                        ? "image://theme/icon-m-pause"
                                        : "image://theme/icon-m-play"
                                sourceSize {
                                    width: Theme.iconSizeMedium
                                    height: Theme.iconSizeMedium
                                }
                            }

                            onClicked: page.playRecording(recordingItem.fileUrl)
                        }

                        Column {
                            width: itemRow.width - playButton.width - deleteButton.width
                                   - 2 * itemRow.spacing
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: Theme.paddingSmall

                            Label {
                                width: parent.width
                                text: qsTr("Запись от %1").arg(modelData.dateText)
                                font.pixelSize: Theme.fontSizeMedium
                                elide: Text.ElideRight
                            }

                            Label {
                                width: parent.width
                                text: modelData.durationText + "  •  " + modelData.sizeText
                                font.pixelSize: Theme.fontSizeExtraSmall
                                color: Theme.secondaryColor
                            }

                            Item {
                                width: parent.width
                                height: 2
                                visible: page.sameSource(recordingItem.fileUrl)
                                         && player.playbackState !== MediaPlayer.StoppedState

                                Rectangle {
                                    anchors.fill: parent
                                    color: Theme.secondaryColor
                                    opacity: 0.25
                                }

                                Rectangle {
                                    width: parent.width
                                            * (player.duration > 0
                                               ? Math.min(1.0, player.position / player.duration)
                                               : 0.0)
                                    height: parent.height
                                    color: Theme.highlightColor
                                }
                            }
                        }

                        IconButton {
                            id: deleteButton
                            objectName: "deleteButton"
                            anchors.verticalCenter: parent.verticalCenter
                            enabled: recorder.state === "stopped"

                            icon {
                                source: "image://theme/icon-m-delete"
                                sourceSize {
                                    width: Theme.iconSizeMedium
                                    height: Theme.iconSizeMedium
                                }
                            }

                            onClicked: {
                                var url = recordingItem.fileUrl
                                var path = recordingItem.filePath
                                remorse.execute(qsTr("Удалить запись?"), function() {
                                    if (page.sameSource(url))
                                        player.stop()
                                    recorder.removeRecording(path)
                                })
                            }
                        }
                    }
                }
            }
        }
    }
}
