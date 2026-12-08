#ifndef OBJECT3WINDOW_H
#define OBJECT3WINDOW_H

#include <QMainWindow>
#include <QLocalServer>
#include <QLocalSocket>
#include <QVector>
#include <QPoint>

class Object3Window : public QMainWindow {
    Q_OBJECT

public:
    Object3Window(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event);

private slots:
    void onNewConnection();

private:
    void readPointsFromClipboard();

    QLocalServer *server;
    QVector<QPoint> points;
};

#endif // OBJECT3WINDOW_H