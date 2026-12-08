#ifndef OBJECT2WINDOW_H
#define OBJECT2WINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLabel>
#include <QLocalServer>
#include <QLocalSocket>

class Object2Window : public QMainWindow {
    Q_OBJECT

public:
    Object2Window(QWidget *parent = nullptr);

private slots:
    void onNewConnection();

private:
    void generatePoints(int nPoint, int xMin, int xMax, int yMin, int yMax);

    QTableWidget *table;
    QLocalServer *server;
};

#endif // OBJECT2WINDOW_H