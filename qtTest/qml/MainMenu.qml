import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#16213e" }
            GradientStop { position: 1.0; color: "#0f3460" }
        }
    }

    Column {
        anchors.centerIn: parent
        spacing: 20

        Button {
            width: 300
            height: 60
            text: "Новая игра"
            onClicked: gameEngine.startNewGame()
        }

        Button {
            width: 300
            height: 60
            text: "Загрузить"
            visible: gameEngine.hasSaves
            onClicked: gameEngine.loadGame()
        }

        Button {
            width: 300
            height: 60
            text: "Настройки"
            onClicked: gameEngine.openSettings()
        }

        Button {
            width: 300
            height: 60
            text: "Выйти"
            onClicked: gameEngine.exitGame()
        }
    }
}