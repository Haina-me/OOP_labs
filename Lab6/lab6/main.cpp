#include <QApplication>
#include "lab6Window.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    Lab6Window window;
    window.show();

    return app.exec();
}