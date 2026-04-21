#include "datamanager.h"
#include "mainwindow.h"
#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    DataManager dataManager;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("dataManager",&dataManager);
    engine.load(QUrl(QStringLiteral("qrc:/Dashboard.qml")));


    return a.exec();
}
