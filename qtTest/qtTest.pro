QT += quick qml

CONFIG += c++17

SOURCES += \
    main.cpp \
    src/gameengine.cpp \
    src/savemanager.cpp

HEADERS += \
    src/gameengine.h \
    src/savemanager.h

RESOURCES += \
    assets.qrc

qmlImportPath = $$PWD/qml

# Default rules for deployment
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

CODEC = UTF-8