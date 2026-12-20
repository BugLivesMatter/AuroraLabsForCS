import QtQuick 2.0
import QtSensors 5.0
import Sailfish.Silica 1.0

Page {
    id: page
    allowedOrientations: Orientation.Portrait

    property real sampleX: 0
    property real sampleY: 0
    property real sampleZ: 0
    property bool hasSample: false
    readonly property bool ready: accelerometer.active && hasSample
    readonly property real scaleFactor: Math.max(9.81, Math.sqrt(sampleX * sampleX + sampleY * sampleY))

    Accelerometer {
        id: accelerometer
        active: page.status === PageStatus.Active

        onActiveChanged: {
            if (!active)
                page.hasSample = false
        }

        onReadingChanged: {
            page.sampleX = reading.x
            page.sampleY = reading.y
            page.sampleZ = reading.z
            page.hasSample = true
        }
    }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: content.height + Theme.paddingLarge

        Column {
            id: content
            width: parent.width
            spacing: Theme.paddingLarge

            PageHeader { title: "Пузырьковый уровень" }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * x
                wrapMode: Text.WordWrap
                text: "Положите устройство экраном вверх и слегка наклоните его."
            }

            Rectangle {
                id: level
                width: Math.min(content.width - 2 * Theme.horizontalPageMargin, Theme.itemSizeHuge * 2)
                height: width
                anchors.horizontalCenter: parent.horizontalCenter
                radius: width / 2
                color: "transparent"
                border.color: Theme.secondaryColor
                border.width: 2

                Rectangle {
                    anchors.centerIn: parent
                    width: bubble.width + 4
                    height: width
                    radius: width / 2
                    color: "transparent"
                    border.color: Theme.secondaryColor
                    border.width: 2
                }

                Rectangle {
                    id: bubble
                    readonly property real travel: (level.width - width) / 2 - 3
                    width: level.width / 5
                    height: width
                    radius: width / 2
                    visible: page.ready
                    color: Theme.highlightColor
                    x: (level.width - width) / 2 + travel * page.sampleX / page.scaleFactor
                    y: (level.height - height) / 2 - travel * page.sampleY / page.scaleFactor
                }
            }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * x
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                text: !accelerometer.connectedToBackend ? "Акселерометр недоступен"
                      : !page.ready ? "Ожидание замера"
                      : Math.abs(page.sampleX) < 0.3 && Math.abs(page.sampleY) < 0.3 && page.sampleZ > 0
                        ? "Горизонтально" : "Есть наклон"
            }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * x
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                visible: page.ready
                text: "X %1    Y %2    Z %3 м/с²".arg(page.sampleX.toFixed(2))
                      .arg(page.sampleY.toFixed(2)).arg(page.sampleZ.toFixed(2))
            }
        }
    }
}
