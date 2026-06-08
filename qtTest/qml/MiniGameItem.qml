import QtQuick 2.15

Item {
    id: miniGameRoot
    visible: gameEngine.isMiniGameActive
    z: 1

    // Ограничиваем область отображения (не заходит на диалоговое окно)
    anchors {
        left: parent.left
        right: parent.right
        top: parent.top
        bottom: parent.bottom
        bottomMargin: 200  // Отступ для диалогового окна
    }

    onVisibleChanged: {
        if (visible) {
            clickableItem.opacity = 1;
        }
    }

    // Предмет с индивидуальными координатами
    Image {
        id: clickableItem
        x: gameEngine.itemX
        y: gameEngine.itemY
        width: gameEngine.itemWidth > 0 ? gameEngine.itemWidth : implicitWidth
        height: gameEngine.itemHeight > 0 ? gameEngine.itemHeight : implicitHeight
        source: gameEngine.miniGameItem

        onSourceChanged: {
            opacity = 1;
        }

        Behavior on opacity {
            NumberAnimation { duration: 300 }
        }
    }

    Rectangle {
        id: clickArea
        anchors.centerIn: parent
        width: 300
        height: 300
        color: "transparent"
        // border.color: "yellow"  // Раскомментируйте для отладки
        // border.width: 2
        visible: clickableItem.opacity > 0

        MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor

            onClicked: {
                clickableItem.opacity = 0;
                finishTimer.start();
            }
        }
    }

    Timer {
        id: finishTimer
        interval: 300
        onTriggered: {
            gameEngine.finishMiniGame();
        }
    }
}