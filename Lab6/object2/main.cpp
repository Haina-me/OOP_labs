#include <QApplication>
#include "object2Window.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    Object2Window window;
    window.show();

    return app.exec();
}