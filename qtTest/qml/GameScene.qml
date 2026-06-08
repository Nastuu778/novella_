import QtQuick 2.15
import QtQuick.Controls 2.15
  // Фоновая музыка
import QtMultimedia 5.15

Item {
    id: gameScene
    visible: false

    // 1. Фон
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#1a1a2e" }
            GradientStop { position: 1.0; color: "#16213e" }
        }
    }

    // 2. Информация о главе и сцене
    Rectangle {
        id: chapterInfoBox
        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.topMargin: 15
        width: chapterInfoColumn.width + 20
        height: chapterInfoColumn.height + 20
        color: "#533483"
        radius: 5
        z: 10

        Column {
            id: chapterInfoColumn
            anchors.centerIn: parent
            spacing: 5

            Text {
                text: gameEngine.currentChapter
                color: "white"
                font.pixelSize: 16
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
            }
            Text {
                text: gameEngine.currentScene
                color: "#e94560"
                font.pixelSize: 14
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }
    }

    // 3. Кнопка "Меню" (левый верхний угол)
    Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: 15
        width: menuBtn.width + 20
        height: menuBtn.height + 10
        color: "#e94560"
        radius: 5
        z: 10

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
            }
        }
    }

    // 4. Кнопка "Сохранить" (правый верхний угол)
    Rectangle {
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.margins: 15
        width: saveBtn.width + 20
        height: saveBtn.height + 10
        color: "#4a90e2"
        radius: 5
        z: 10

        Button {
            id: saveBtn
            text: "💾 Сохранить"
            anchors.centerIn: parent
            onClicked: gameEngine.saveGame()

            background: Rectangle {
                color: "transparent"
            }
            contentItem: Text {
                text: parent.text
                color: "white"
                font.pixelSize: 16
                font.bold: true
            }
        }
    }

    // 5. Фоновое изображение сцены
    Image {
        id: backgroundImage
        anchors.fill: parent
        source: gameEngine.currentBackground
        fillMode: Image.PreserveAspectCrop
        z: 0
    }

    CharacterSprite {
        id: characterSprite
    }

    // 6. Диалоговое окно (внизу)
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
        z: 10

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
            onClicked: {
                if (!gameEngine.isMiniGameActive) {  // <-- ДОБАВИТЬ ЭТУ ПРОВЕРКУ
                    gameEngine.nextDialogue();
                }
            }
            cursorShape: Qt.PointingHandCursor
        }
    }

    // 7. Индикатор прогресса
    Text {
        anchors.bottom: dialogueBox.top
        anchors.right: parent.right
        anchors.margins: 10
        text: (gameEngine.currentLineIndex + 1) + " / " + gameEngine.totalLines
        color: "#533483"
        font.pixelSize: 14
    }

    // 8. Панель выбора (появляется при CHOICE)
    Rectangle {
        id: choicePanel
        anchors.centerIn: parent
        width: 400
        height: 180
        color: "#16213e"
        border.color: "#e94560"
        border.width: 3
        radius: 10
        visible: gameEngine.choiceVisible
        z: 20

        Column {
            anchors.centerIn: parent
            spacing: 15
            width: parent.width - 40

            Text {
                text: gameEngine.choiceQuestion
                color: "white"
                font.pixelSize: 18
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
                wrapMode: Text.WordWrap
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
            }

            Button {
                width: parent.width
                text: gameEngine.choiceOption1
                font.pixelSize: 16
                onClicked: gameEngine.makeChoice(1)
            }

            Button {
                width: parent.width
                text: gameEngine.choiceOption2
                font.pixelSize: 16
                onClicked: gameEngine.makeChoice(2)
            }
        }
    }

        // Мини-игра (кликабельный предмет)
    MiniGameItem {
        id: miniGameLayer
    }
    
        // Фоновая музыка
    Audio {
        id: backgroundMusic
        source: "qrc:/assets/audio/background_music.mp3"
        loops: Audio.Infinite
        volume: 0.5
        autoPlay: true
        
        onStatusChanged: {
            console.log("Audio status:", status);
            if (status === Audio.Ready) {
                console.log("Music loaded! Playing...");
                play();
            } else if (status === Audio.Error) {
                console.log("ERROR loading music:", errorString);
            }
        }
        
        onError: {
            console.log("Audio error:", errorString);
        }
    }
}