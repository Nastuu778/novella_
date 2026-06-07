#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "src/gameengine.h" // <--- ИЗМЕНЕНО ОБРАТНО НА src/gameengine.h

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    // Создаем GameEngine в куче, чтобы он жил весь цикл программы
    GameEngine *gameEngine = new GameEngine();
    engine.rootContext()->setContextProperty("gameEngine", gameEngine);

    const QUrl url(QStringLiteral("qrc:/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated, &app, [url](QObject *obj, const QUrl &objUrl)
                     {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1); }, Qt::QueuedConnection);

    engine.load(url);

    return app.exec();
}