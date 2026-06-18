import QtQuick
import QtQuick.Window
import QtQuick.Controls
import QtQuick.Layouts

Window {
    width: 520
    height: 320
    visible: true
    title: "Hello QML + qi"

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 18

        Text {
            text: helloController.message
            font.pixelSize: 24
            horizontalAlignment: Text.AlignHCenter
            Layout.alignment: Qt.AlignHCenter
        }

        Button {
            text: "Say hello via qi"
            Layout.alignment: Qt.AlignHCenter
            onClicked: helloController.sayHello()
        }
    }
}