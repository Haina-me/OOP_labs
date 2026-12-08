#include "lab6Window.h"
#include "inputDialog.h"
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QLabel>
#include <QProcess>
#include <QCoreApplication>
#include <QThread>

Lab6Window::Lab6Window(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Lab6 — керуюча програма");
    resize(880, 150);
    move(60, 60);

    QMenu *workMenu = menuBar()->addMenu("Робота");
    QAction *runAction = workMenu->addAction("Виконати");
    connect(runAction, &QAction::triggered, this, &Lab6Window::onRun);

}

bool Lab6Window::connectToObject(QLocalSocket &socket, const QString &serverName, const QString &exeName) {
    socket.connectToServer(serverName);
    if (socket.waitForConnected(150)) {
        return true;
    } //0,15c

    QString exePath = QCoreApplication::applicationDirPath() + "/" + exeName;
    QProcess::startDetached(exePath);

    for (int i = 0; i < 20; i++) {
        QThread::msleep(100);
        socket.connectToServer(serverName);
        if (socket.waitForConnected(100)) {
            return true;
        }
    }
    return false;
}

void Lab6Window::onRun() {
    InputDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;

    QLocalSocket sock2;
    if (!connectToObject(sock2, "Lab6_Object2", "Object2.exe")) return;

    QString cmd = QString("GEN %1 %2 %3 %4 %5\n")
                      .arg(dlg.nPoint())
                      .arg(dlg.xMin())
                      .arg(dlg.xMax())
                      .arg(dlg.yMin())
                      .arg(dlg.yMax());
    sock2.write(cmd.toUtf8());
    sock2.flush();

    if (sock2.waitForReadyRead(3000)) {
        QString reply = QString::fromUtf8(sock2.readAll()).trimmed();
        if (reply == "DONE") {
            QLocalSocket sock3;
            if (connectToObject(sock3, "Lab6_Object3", "Object3.exe")) {
                sock3.write("DRAW\n");
                sock3.flush();
                sock3.waitForBytesWritten(500);
            }
        }
    }
}

void Lab6Window::sendQuit(const QString &serverName) {
    QLocalSocket socket;
    socket.connectToServer(serverName);
    if (socket.waitForConnected(150)) {
        socket.write("QUIT\n");
        socket.flush();
        socket.waitForBytesWritten(200);
    }
}

void Lab6Window::closeEvent(QCloseEvent *event) {
    sendQuit("Lab6_Object2");
    sendQuit("Lab6_Object3");
    event->accept();
}