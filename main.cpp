#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "ResumeController.h"


int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    ResumeController controller;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("resumeCtrl", &controller);
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("ResumeEditor", "Main");

    return QGuiApplication::exec();
}
