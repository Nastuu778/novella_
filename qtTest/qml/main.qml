import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15

Window {
    visible: true
    width: 1024
    height: 768
    title: qsTr("Моя Визуальная Новелла")
    color: "black"

    MainMenu {
        id: mainMenu
        anchors.fill: parent
        visible: gameEngine.gameState === "menu"
    }

    GameScene {
        id: gameScene
        anchors.fill: parent
        visible: gameEngine.gameState === "playing"
    }

    SettingsView {
        id: settingsView
        anchors.fill: parent
        visible: gameEngine.gameState === "settings"
    }

    LoadScreen {
        id: loadScreen
        anchors.fill: parent
        visible: gameEngine.gameState === "load"
    }
}