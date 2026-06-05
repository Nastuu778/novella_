import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: gameScene
    visible: false

    // 1. Фон игры (самый нижний слой)
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#1a1a2e" }
            GradientStop { position: 1.0; color: "#16213e" }
        }
    }

    // 2. Игровая сцена (локация)
    Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: dialogueBox.top
        anchors.margins: 20
        color: "#0f3460"
        radius: 10
        border.color: "#533483"
        border.width: 2

        Text {
            anchors.centerIn: parent
            text: " Локация: Комната\n\nНажмите на диалог, чтобы продолжить..."
            color: "#a0a0a0"
            font.pixelSize: 18
            horizontalAlignment: Text.AlignHCenter
        }
    }

    // 3. Диалоговое окно внизу
    Rectangle {
        id: dialogueBox
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 20
        height: 150
        color: "#16213e"
        radius: 10
        border.color: "#e94560"
        border.width: 3

        Column {
            anchors.fill: parent
            anchors.margins: 15
            spacing: 10

            Text {
                id: speakerName
                text: gameEngine.currentSpeaker
                font.pixelSize: 20
                font.bold: true
                color: "#e94560"
                visible: text !== ""
            }

            Text {
                id: dialogueText
                text: gameEngine.currentDialogue
                font.pixelSize: 16
                color: "white"
                wrapMode: Text.WordWrap
                width: parent.width
            }
        }

        MouseArea {
            anchors.fill: parent
            onClicked: gameEngine.nextDialogue()
            cursorShape: Qt.PointingHandCursor
        }
    }

    // 4. Индикатор прогресса
    Text {
        anchors.bottom: dialogueBox.top
        anchors.right: parent.right
        anchors.margins: 10
        text: gameEngine.currentLineIndex + " / " + gameEngine.totalLines
        color: "#533483"
        font.pixelSize: 14
    }

    // 5. Кнопка "Меню" (САМЫЙ ВЕРХНИЙ СЛОЙ - объявлена последней!)
    Rectangle {
        id: menuButton
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: 15
        width: menuBtn.width + 20
        height: menuBtn.height + 10
        color: "#e94560"
        radius: 5
        z: 10  // Принудительно поднимаем наверх

        Button {
            id: menuBtn
            text: "← Меню"
            anchors.centerIn: parent
            onClicked: gameEngine.backToMenu()
            
            background: Rectangle {
                color: "transparent"
            }
            contentItem: Text {
                text: parent.text
                color: "white"
                font.pixelSize: 16
                font.bold: true
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }
}