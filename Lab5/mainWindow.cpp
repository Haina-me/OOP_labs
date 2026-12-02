#include "mainwindow.h"
#include <QMenuBar>
#include <QMessageBox>
#include <QToolBar>
#include <QActionGroup>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    resize(800, 600);
    setWindowTitle("Крапка");

    editor = new MyEditor(this);
    setCentralWidget(editor);
    setupMenu();
}

MainWindow::~MainWindow() {
    delete editor;
}

void MainWindow::setupMenu() {
    //меню файл
    QMenu *fileMenu = menuBar()->addMenu("Файл");
    QAction *actExit = fileMenu->addAction("Вихід");
    connect(actExit, &QAction::triggered, this, &QWidget::close);

    //меню об'єкти
    QMenu *objMenu = menuBar()->addMenu("Об'єкти");
    QActionGroup *group = new QActionGroup(this);

    QAction *actPoint = objMenu->addAction("Крапка");
    QAction *actLine = objMenu->addAction("Лінія");
    QAction *actRect = objMenu->addAction("Прямокутник");
    QAction *actEllipse = objMenu->addAction("Еліпс");
    QAction *actLineWithRound = objMenu->addAction("Лінія+круг");
    QAction *actCube = objMenu->addAction("Куб");

    actPoint->setCheckable(true);
    actLine->setCheckable(true);
    actRect->setCheckable(true);
    actEllipse->setCheckable(true);
    actLineWithRound->setCheckable(true);
    actCube->setCheckable(true);
    actPoint->setChecked(true);

    group->addAction(actPoint);
    group->addAction(actLine);
    group->addAction(actRect);
    group->addAction(actEllipse);
    group->addAction(actLineWithRound);
    group->addAction(actCube);

    connect(actPoint, &QAction::triggered, this, [this]() { editor->setShapeType(PointType); setWindowTitle("Крапка"); });
    connect(actLine, &QAction::triggered, this, [this]() { editor->setShapeType(LineType); setWindowTitle("Лінія"); });
    connect(actRect, &QAction::triggered, this, [this]() { editor->setShapeType(RectType); setWindowTitle("Прямокутник"); });
    connect(actEllipse, &QAction::triggered, this, [this]() { editor->setShapeType(EllipseType); setWindowTitle("Еліпс"); });
    connect(actLineWithRound, &QAction::triggered, this, [this]() { editor->setShapeType(LineWithRoundType); setWindowTitle("Лінія+круг"); });
    connect(actCube, &QAction::triggered, this, [this]() { editor->setShapeType(CubeType); setWindowTitle("Куб"); });



    //меню довідка
    QMenu *helpMenu = menuBar()->addMenu("Довідка");
    QAction *actAbout = helpMenu->addAction("Про програму");
    connect(actAbout, &QAction::triggered, this, [this]() {
        QMessageBox::about(this, "Довідка", "Графічний редактор");
    });

    //3 лаба
    QToolBar* toolbar = addToolBar("Об'єкти");
    toolbar->setToolButtonStyle(Qt::ToolButtonIconOnly);

    toolbar->addAction(actPoint);
    toolbar->addAction(actLine);
    toolbar->addAction(actRect);
    toolbar->addAction(actEllipse);
    toolbar->addAction(actLineWithRound);
    toolbar->addAction(actCube);

    actPoint->setIcon(QIcon(":/icons/point.png"));
    actPoint->setToolTip("Крапка");

    actLine->setIcon(QIcon(":/icons/line.png"));
    actLine->setToolTip("Лінія");

    actRect->setIcon(QIcon(":/icons/rect.png"));
    actRect->setToolTip("Прямокутник");

    actEllipse->setIcon(QIcon(":/icons/ellipse.png"));
    actEllipse->setToolTip("Еліпс");

    actLineWithRound->setIcon(QIcon(":/icons/lineWithRound.png"));
    actLineWithRound->setToolTip("Лінія+круг");

    actCube->setIcon(QIcon(":/icons/cube.png"));
    actCube->setToolTip("Куб");

}
