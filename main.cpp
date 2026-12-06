#include "mainwindow.h"
#include <QApplication>
#include <QFile>
#include <QDebug>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Загрузка темной темы
    QFile styleFile("style.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        app.setStyleSheet(styleFile.readAll());
        styleFile.close();
    } else {
        qDebug() << "Не удалось загрузить style.qss. Проверьте, что файл лежит рядом с exe.";
    }

    MainWindow mainWindow;
    mainWindow.showMaximized();
    return app.exec();
}