import QtQuick 2.15

Item {
    id: characterRoot
    visible: gameEngine.currentCharacter !== ""
    z: 2  // Над фоном (z: 0), под мини-играми (z: 4) и диалогом (z: 10)

    anchors.fill: parent

    // Спрайт персонажа в исходном размере (1920x1080)
    Image {
        id: characterImage
        anchors.fill: parent  // Заполняет весь экран
        source: gameEngine.currentCharacter
        // БЕЗ fillMode - просто как есть
        // БЕЗ width/height - исходный размер

        opacity: 0
        visible: source !== ""
        
        Behavior on opacity {
            NumberAnimation { duration: 300 }
        }
        
        onSourceChanged: {
            opacity = 1;
        }
    }
}