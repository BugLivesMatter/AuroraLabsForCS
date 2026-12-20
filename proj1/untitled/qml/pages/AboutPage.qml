import QtQuick 2.0
import Sailfish.Silica 1.0

Page {
    objectName: "aboutPage"
    allowedOrientations: Orientation.All

    SilicaFlickable {
        objectName: "flickable"
        anchors.fill: parent
        contentHeight: layout.height + Theme.paddingLarge

        Column {
            id: layout
            objectName: "layout"
            width: parent.width
            spacing: Theme.paddingSmall

            PageHeader {
                objectName: "pageHeader"
                title: qsTr("О приложении")
            }

            Label {
                objectName: "descriptionText"
                anchors { left: parent.left; right: parent.right; margins: Theme.horizontalPageMargin }
                color: palette.highlightColor
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.WordWrap
                text: qsTr("«Диктофон» — простое приложение для ОС Аврора, "
                           + "которое записывает звук с микрофона, позволяет "
                           + "поставить запись на паузу и сохраняет несколько "
                           + "записей в отдельную папку.")
            }

            SectionHeader {
                objectName: "featuresHeader"
                text: qsTr("Возможности")
            }

            Label {
                objectName: "featuresText"
                anchors { left: parent.left; right: parent.right; margins: Theme.horizontalPageMargin }
                color: palette.highlightColor
                font.pixelSize: Theme.fontSizeSmall
                textFormat: Text.RichText
                wrapMode: Text.WordWrap
                text: qsTr("• запись звука с микрофона;<br>"
                           + "• пауза и продолжение записи;<br>"
                           + "• таймер записи в формате мм:сс;<br>"
                           + "• список сохранённых записей с датой, длительностью и размером;<br>"
                           + "• воспроизведение и удаление записей.")
            }

            SectionHeader {
                objectName: "technologyHeader"
                text: qsTr("Технологии")
            }

            Label {
                objectName: "technologyText"
                anchors { left: parent.left; right: parent.right; margins: Theme.horizontalPageMargin }
                color: palette.highlightColor
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.WordWrap
                text: qsTr("QML, Sailfish Silica, C++ и QtMultimedia "
                           + "(QAudioRecorder для записи, MediaPlayer для "
                           + "воспроизведения).")
            }

            SectionHeader {
                objectName: "licenseHeader"
                text: qsTr("Лицензия")
            }

            Label {
                objectName: "licenseText"
                anchors { left: parent.left; right: parent.right; margins: Theme.horizontalPageMargin }
                color: palette.highlightColor
                font.pixelSize: Theme.fontSizeSmall
                wrapMode: Text.WordWrap
                text: qsTr("Исходный код распространяется по лицензии "
                           + "3-Clause BSD License.")
            }
        }
    }
}
