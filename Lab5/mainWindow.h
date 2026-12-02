#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "myEditor.h"
#include "myTable.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    MyEditor* editor;
    MyTable *tableWindow;
    void setupMenu();

};

#endif // MAINWINDOW_H