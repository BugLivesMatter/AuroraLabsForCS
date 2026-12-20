import QtQuick 2.0
import QtMultimedia 5.6
import Sailfish.Silica 1.0

Page {
    id: page
    allowedOrientations: Orientation.Portrait

    property bool cameraOpen: false
    property bool clipPending: false
    property url lastClip
    property string mediaError: ""
    readonly property bool recording: camera.videoRecorder.recorderState === CameraRecorder.RecordingState

    function playFile(file) {
        mediaError = ""
        player.stop()
        player.source = file
        player.play()
    }

    function finishClip() {
        var recorder = camera.videoRecorder
        if (!clipPending || recorder.recorderState !== CameraRecorder.StoppedState
                || recorder.recorderStatus !== CameraRecorder.LoadedStatus)
            return

        lastClip = recorder.actualLocation
        clipPending = false
    }

    Camera {
        id: camera
        cameraState: page.cameraOpen ? Camera.ActiveState : Camera.UnloadedState
        captureMode: Camera.CaptureVideo

        onError: {
            page.mediaError = errorString
            page.clipPending = false
            page.cameraOpen = false
        }
    }

    Connections {
        target: camera.videoRecorder
        onRecorderStatusChanged: page.finishClip()
        onRecorderStateChanged: page.finishClip()
        onError: {
            page.mediaError = errorString
            page.clipPending = false
        }
    }

    MediaPlayer {
        id: player
        onError: page.mediaError = errorString
    }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: content.height + Theme.paddingLarge

        Column {
            id: content
            width: parent.width
            spacing: Theme.paddingMedium

            PageHeader { title: "Мультимедиа" }

            Rectangle {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * x
                height: width * 9 / 16
                color: "black"

                VideoOutput {
                    anchors.fill: parent
                    source: page.cameraOpen ? camera : player
                }

                Label {
                    anchors.centerIn: parent
                    visible: !page.cameraOpen
                             && (!player.hasVideo || player.playbackState === MediaPlayer.StoppedState)
                    color: "white"
                    text: player.playbackState === MediaPlayer.PlayingState
                          ? "Воспроизведение звука" : "Клип не воспроизводится"
                }
            }

            Button {
                anchors.horizontalCenter: parent.horizontalCenter
                width: content.width - 2 * Theme.horizontalPageMargin
                text: page.cameraOpen ? "Закрыть камеру" : "Открыть камеру"
                enabled: !page.clipPending
                onClicked: {
                    player.stop()
                    page.mediaError = ""
                    page.cameraOpen = !page.cameraOpen
                }
            }

            Button {
                visible: page.cameraOpen
                anchors.horizontalCenter: parent.horizontalCenter
                width: content.width - 2 * Theme.horizontalPageMargin
                text: page.recording ? "Остановить запись" : "Записать клип"
                enabled: page.recording || (!page.clipPending
                         && camera.videoRecorder.recorderStatus === CameraRecorder.LoadedStatus)
                onClicked: {
                    if (page.recording) {
                        camera.videoRecorder.stop()
                    } else {
                        page.mediaError = ""
                        page.clipPending = true
                        camera.videoRecorder.record()
                    }
                }
            }

            Button {
                visible: !page.cameraOpen
                anchors.horizontalCenter: parent.horizontalCenter
                width: content.width - 2 * Theme.horizontalPageMargin
                text: "Воспроизвести звук"
                onClicked: page.playFile(Qt.resolvedUrl("../media/tone.wav"))
            }

            Button {
                visible: !page.cameraOpen
                anchors.horizontalCenter: parent.horizontalCenter
                width: content.width - 2 * Theme.horizontalPageMargin
                text: "Воспроизвести клип"
                enabled: page.lastClip.toString().length > 0
                onClicked: page.playFile(page.lastClip)
            }

            Button {
                visible: player.playbackState === MediaPlayer.PlayingState
                anchors.horizontalCenter: parent.horizontalCenter
                width: content.width - 2 * Theme.horizontalPageMargin
                text: "Остановить воспроизведение"
                onClicked: player.stop()
            }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * x
                wrapMode: Text.WordWrap
                visible: text.length > 0
                text: page.mediaError.length > 0 ? page.mediaError
                      : page.recording ? "Идёт запись"
                      : page.clipPending ? "Подготовка или сохранение клипа…"
                      : page.lastClip.toString().length > 0 && page.cameraOpen
                        ? "Клип сохранён. Закройте камеру для просмотра." : ""
            }
        }
    }
}
