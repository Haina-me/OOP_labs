#include "object2Window.h"
#include <QHeaderView>
#include <QClipboard>
#include <QApplication>
#include <QRandomGenerator>
#include <QStringList>

Object2Window::Object2Window(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Object2 — Генератор точок");
    resize(340, 460);
    move(60, 260);

    table = new QTableWidget(0, 2, this);
    table->setHorizontalHeaderLabels({"X", "Y"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    setCentralWidget(table);

    server = new QLocalServer(this);
    server->listen("Lab6_Object2");

    connect(server, &QLocalServer::newConnection, this, &Object2Window::onNewConnection);
}

void Object2Window::onNewConnection() {
    QLocalSocket *client = server->nextPendingConnection();

    connect(client, &QLocalSocket::readyRead, this, [this, client]() {
        QString command = QString::fromUtf8(client->readAll()).trimmed();

        if (command == "QUIT") {
            QApplication::quit();
            return;
        }

        if (command.startsWith("GEN")) {
            QStringList parts = command.split(' ', Qt::SkipEmptyParts);
            int nPoint = parts[1].toInt();
            int xMin   = parts[2].toInt();
            int xMax   = parts[3].toInt();
            int yMin   = parts[4].toInt();
            int yMax   = parts[5].toInt();

            generatePoints(nPoint, xMin, xMax, yMin, yMax);

            showNormal();
            raise();

            client->write("DONE\n");
            client->flush();
            client->disconnectFromServer();
        }
    });

    connect(client, &QLocalSocket::disconnected, client, &QLocalSocket::deleteLater);
}

void Object2Window::generatePoints(int nPoint, int xMin, int xMax, int yMin, int yMax) {
    table->setRowCount(0);
    QStringList clipboardLines;

    for (int i = 0; i < nPoint; i++) {
        int x = QRandomGenerator::global()->bounded(xMin, xMax + 1);
        int y = QRandomGenerator::global()->bounded(yMin, yMax + 1);

        table->insertRow(i);
        table->setItem(i, 0, new QTableWidgetItem(QString::number(x)));
        table->setItem(i, 1, new QTableWidgetItem(QString::number(y)));

        clipboardLines.append(QString("%1\t%2").arg(x).arg(y));
    }

    QApplication::clipboard()->setText(clipboardLines.join("\n"));
}