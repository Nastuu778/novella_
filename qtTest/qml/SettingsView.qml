import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    Rectangle {
        anchors.fill: parent
        color: "#1a1a2e"
        opacity: 0.9
    }

    Rectangle {
        width: 400
        height: 300
        anchors.centerIn: parent
        color: "#16213e"
        radius: 10
        border.color: "#e94560"
        border.width: 2

        Column {
            anchors.centerIn: parent
            spacing: 30

            Text {
                text: "Настройки"
                font.pixelSize: 28
                font.bold: true
                color: "#e94560"
                anchors.horizontalCenter: parent.horizontalCenter
            }

            Row {
                spacing: 15
                anchors.horizontalCenter: parent.horizontalCenter

                Text {
                    text: "Громкость:"
                    color: "white"
                    font.pixelSize: 18
                }

                Slider {
                    id: volumeSlider // <--- ДОБАВЛЕН ID
                    width: 200
                    from: 0
                    to: 100
                    value: gameEngine.audioVolume
                    onValueChanged: gameEngine.audioVolume = value
                }

                Text {
                    text: Math.round(volumeSlider.value) + "%" // <--- ИСПРАВЛЕНО slider на volumeSlider
                    color: "white"
                    font.pixelSize: 18
                }
            }

            Button {
                text: "Назад"
                anchors.horizontalCenter: parent.horizontalCenter
                onClicked: gameEngine.closeSettings()
            }
        }
    }
}