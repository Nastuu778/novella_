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
        id: savesListView
        anchors.centerIn: parent
        width: 700
        height: 400
        model: gameEngine.savesList
        spacing: 15

        delegate: Rectangle {
            id: saveDelegate
            width: 700
            height: 80
            color: "#16213e"
            border.color: "#e94560"
            border.width: 2
            radius: 10

            Row {
                anchors.centerIn: parent
                spacing: 20
                width: parent.width - 40

                Column {
                    width: 300
                    spacing: 5

                    Text {
                        text: "Глава " + modelData.chapter + " - " + modelData.chapterTitle
                        color: "white"
                        font.pixelSize: 16
                        font.bold: true
                        wrapMode: Text.WordWrap
                    }

                    Text {
                        text: "Сцена " + modelData.scene + " - " + modelData.sceneTitle
                        color: "#a0a0a0"
                        font.pixelSize: 14
                    }
                }

                Button {
                    id: loadButton
                    text: "Загрузить"
                    width: 120
                    height: 40
                    onClicked: {
                        gameEngine.loadGame(index);
                    }
                }

                Button {
                    id: deleteButton
                    text: "🗑 Удалить"
                    width: 120
                    height: 40
                    onClicked: {
                        deleteDialog.saveIndex = index;
                        deleteDialog.visible = true;
                    }
                }
            }
        }
    }

    // Диалог подтверждения удаления
    Rectangle {
        id: deleteDialog
        visible: false
        anchors.centerIn: parent
        width: 300
        height: 150
        color: "#16213e"
        border.color: "#e94560"
        border.width: 3
        radius: 10
        z: 30

        property int saveIndex: -1

        Column {
            anchors.centerIn: parent
            spacing: 15

            Text {
                text: "Удалить это сохранение?"
                color: "white"
                font.pixelSize: 18
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
            }

            Row {
                spacing: 20
                anchors.horizontalCenter: parent.horizontalCenter

                Button {
                    text: "Да"
                    width: 80
                    onClicked: {
                        gameEngine.deleteSave(deleteDialog.saveIndex);
                        deleteDialog.visible = false;
                    }
                }

                Button {
                    text: "Нет"
                    width: 80
                    onClicked: deleteDialog.visible = false
                }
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