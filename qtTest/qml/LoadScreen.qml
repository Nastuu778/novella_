import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: loadScreen
    visible: false

    Rectangle {
        anchors.fill: parent
        color: "#1a1a2e"
    }

    Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: 15
        width: backBtn.width + 20
        height: backBtn.height + 10
        color: "#e94560"
        radius: 5
        z: 10

        Button {
            id: backBtn
            text: "← Назад"
            anchors.centerIn: parent
            onClicked: gameEngine.backToMenu()
            
            background: Rectangle { color: "transparent" }
            contentItem: Text {
                text: parent.text
                color: "white"
                font.pixelSize: 16
                font.bold: true
            }
        }
    }

    Text {
        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.margins: 50
        text: "Загрузка игры"
        font.pixelSize: 32
        font.bold: true
        color: "white"
    }

    ListView {
        anchors.centerIn: parent
        width: 600
        height: 400
        model: gameEngine.savesList
        spacing: 15

        delegate: Rectangle {
            width: 600
            height: 80
            color: "#16213e"
            border.color: "#e94560"
            border.width: 2
            radius: 10

            Column {
                anchors.centerIn: parent
                spacing: 5

                Text {
                    text: "Глава " + modelData.chapter + " - " + modelData.chapterTitle
                    color: "white"
                    font.pixelSize: 18
                    font.bold: true
                }

                Text {
                    text: "Сцена " + modelData.scene + " - " + modelData.sceneTitle
                    color: "#a0a0a0"
                    font.pixelSize: 14
                }
            }

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: gameEngine.loadGame(index)
            }
        }
    }

    Text {
        anchors.bottom: parent.bottom
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.margins: 20
        text: gameEngine.savesList.length === 0 ? "Нет сохранений" : ""
        color: "#a0a0a0"
        font.pixelSize: 18
    }
}