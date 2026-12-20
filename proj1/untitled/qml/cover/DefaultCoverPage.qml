import QtQuick 2.0
import Sailfish.Silica 1.0

CoverBackground {
    id: cover
    objectName: "defaultCover"

    Column {
        anchors.centerIn: parent
        width: parent.width - 2 * Theme.paddingLarge
        spacing: Theme.paddingSmall

        Label {
            anchors.horizontalCenter: parent.horizontalCenter
            text: qsTr("Диктофон")
            color: Theme.primaryColor
            font.pixelSize: Theme.fontSizeSmall
        }

        Label {
            anchors.horizontalCenter: parent.horizontalCenter
            text: recorder.elapsedText
            color: recorder.state === "recording"
                   ? Theme.highlightColor
                   : Theme.primaryColor
            font.pixelSize: Theme.fontSizeHuge
        }

        Label {
            anchors.horizontalCenter: parent.horizontalCenter
            text: recorder.stateText
            color: Theme.secondaryColor
            font.pixelSize: Theme.fontSizeExtraSmall
        }

        Label {
            anchors.horizontalCenter: parent.horizontalCenter
            visible: recorder.recordings.length > 0
            text: qsTr("Записей: %1").arg(recorder.recordings.length)
            color: Theme.secondaryColor
            font.pixelSize: Theme.fontSizeExtraSmall
        }
    }

    CoverActionList {
        CoverAction {
            iconSource: recorder.state === "stopped"
                        ? "image://theme/icon-m-play"
                        : "image://theme/icon-m-stop"

            onTriggered: {
                if (recorder.state === "stopped")
                    recorder.start()
                else
                    recorder.stop()
            }
        }
    }
}
