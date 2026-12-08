#include "object3Window.h"
#include <QApplication>
#include <QClipboard>
#include <QPainter>
#include <QPolygon>
#include <QStringList>
#include <algorithm>

Object3Window::Object3Window(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Object3 — графік функції");
    resize(520, 460);
    move(420, 260);

    server = new QLocalServer(this);
    server->listen("Lab6_Object3");

    connect(server, &QLocalServer::newConnection, this, &Object3Window::onNewConnection);
}

void Object3Window::onNewConnection() {
    QLocalSocket *client = server->nextPendingConnection();

    connect(client, &QLocalSocket::readyRead, this, [this, client]() {
        QString command = QString::fromUtf8(client->readAll()).trimmed();

        if (command == "QUIT") {
            QApplication::quit();
            return;
        }

        if (command == "DRAW") {
            readPointsFromClipboard();
            update();
            showNormal();
            raise();
        }
    });

    connect(client, &QLocalSocket::disconnected, client, &QLocalSocket::deleteLater);
}

void Object3Window::readPointsFromClipboard() {
    points.clear();
    QString text = QApplication::clipboard()->text();

    QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    for (const QString &line : lines) {
        QStringList coords = line.split('\t', Qt::SkipEmptyParts);
        if (coords.size() == 2) {
            points.append(QPoint(coords[0].toInt(), coords[1].toInt()));
        }
    }

    std::sort(points.begin(), points.end(), [](const QPoint &a, const QPoint &b) {
        return a.x() < b.x();
    });
}

void Object3Window::paintEvent(QPaintEvent *) {
    if (points.isEmpty()) return;

    QPainter painter(this);

    int minX = points.first().x();
    int maxX = points.last().x();
    int minY = points.first().y();
    int maxY = points.first().y();

    for (const QPoint &p : points) {
        if (p.y() < minY) minY = p.y();
        if (p.y() > maxY) maxY = p.y();
    }

    if (minX == maxX) { minX -= 1; maxX += 1; }
    if (minY == maxY) { minY -= 1; maxY += 1; }

    int pad = 50;
    int plotW = width() - 2 * pad;
    int plotH = height() - 2 * pad;

    auto toScreenX = [&](double x) -> int {
        return pad + (x - minX) / (maxX - minX) * plotW;
    };
    auto toScreenY = [&](double y) -> int {
        return height() - pad - (y - minY) / (maxY - minY) * plotH;
    };

    int axisX = qBound(pad, toScreenX(0), width() - pad);
    int axisY = qBound(pad, toScreenY(0), height() - pad);

    // Осі координат
    painter.drawLine(pad, axisY, width() - pad, axisY);
    painter.drawLine(axisX, pad, axisX, height() - pad);
    painter.drawText(width() - pad + 10, axisY + 4, "X");
    painter.drawText(axisX - 4, pad - 10, "Y");

    // Поділки та числові підписи на осях
    int ticks = 5;
    for (int i = 0; i <= ticks; i++) {
        int valX = minX + i * (maxX - minX) / ticks;
        int sx = toScreenX(valX);
        painter.drawLine(sx, axisY - 4, sx, axisY + 4);
        painter.drawText(sx - 25, axisY + 6, 50, 20, Qt::AlignCenter, QString::number(valX));

        int valY = minY + i * (maxY - minY) / ticks;
        int sy = toScreenY(valY);
        painter.drawLine(axisX - 4, sy, axisX + 4, sy);
        painter.drawText(axisX - 48, sy - 10, 42, 20, Qt::AlignRight | Qt::AlignVCenter, QString::number(valY));
    }

    // Лінія графіка y = f(x)
    QPolygon polyline;
    for (const QPoint &p : points) {
        polyline << QPoint(toScreenX(p.x()), toScreenY(p.y()));
    }

    painter.setPen(QPen(Qt::blue, 2));
    painter.drawPolyline(polyline);
}