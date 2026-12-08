#ifndef LAB6WINDOW_H
#define LAB6WINDOW_H

#include <QMainWindow>
#include <QLocalSocket>
#include <QCloseEvent>

class Lab6Window : public QMainWindow {
    Q_OBJECT

public:
    Lab6Window(QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event);

private slots:
    void onRun();

private:
    bool connectToObject(QLocalSocket &socket, const QString &serverName, const QString &exeName);
    void sendQuit(const QString &serverName);
};

#endif // LAB6WINDOW_H