import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: mainMenuRoot
    visible: true

    // Фоновое изображение (пока градиент, можно заменить на картинку)
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#16213e" }
            GradientStop { position: 1.0; color: "#0f3460" }
        }
    }

    // Заголовок игры
    Text {
        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.topMargin: 80
        text: "История Черныша и Марии"
        font.pixelSize: 36
        font.bold: true
        color: "#e94560"
        style: Text.Outline
        styleColor: "black"
    }

    // Контейнер для кнопок по центру
    Column {
        anchors.centerIn: parent
        spacing: 20

        // --- КНОПКА: НОВАЯ ИГРА ---
        Button {
            width: 300
            height: 60
            text: "Новая игра"
            onClicked: gameEngine.startNewGame()
            
            background: Rectangle {
                color: parent.hovered ? "#4a90e2" : "#2c3e50"
                border.color: "white"
                border.width: 2
                radius: 5
                Behavior on color { ColorAnimation { duration: 200 } }
            }
            contentItem: Text {
                text: parent.text
                color: "white"
                font.pixelSize: 24
                font.bold: true
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        // --- КНОПКА: ЗАГРУЗИТЬ ---
        // Видна ТОЛЬКО если есть сохранения
        Button {
            width: 300
            height: 60
            text: "Загрузить"
            visible: gameEngine.hasSaves
            onClicked: gameEngine.showLoadScreen()
            
            background: Rectangle {
                color: parent.hovered ? "#4a90e2" : "#2c3e50"
                border.color: "white"
                border.width: 2
                radius: 5
                Behavior on color { ColorAnimation { duration: 200 } }
            }
            contentItem: Text {
                text: parent.text
                color: "white"
                font.pixelSize: 24
                font.bold: true
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        // --- КНОПКА: НАСТРОЙКИ ---
        Button {
            width: 300
            height: 60
            text: "Настройки"
            onClicked: gameEngine.openSettings()
            
            background: Rectangle {
                color: parent.hovered ? "#4a90e2" : "#2c3e50"
                border.color: "white"
                border.width: 2
                radius: 5
                Behavior on color { ColorAnimation { duration: 200 } }
            }
            contentItem: Text {
                text: parent.text
                color: "white"
                font.pixelSize: 24
                font.bold: true
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        // --- КНОПКА: ВЫЙТИ ---
        Button {
            width: 300
            height: 60
            text: "Выйти"
            onClicked: gameEngine.exitGame()
            
            background: Rectangle {
                color: parent.hovered ? "#e74c3c" : "#c0392b"
                border.color: "white"
                border.width: 2
                radius: 5
                Behavior on color { ColorAnimation { duration: 200 } }
            }
            contentItem: Text {
                text: parent.text
                color: "white"
                font.pixelSize: 24
                font.bold: true
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }
}