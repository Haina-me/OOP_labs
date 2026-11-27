#include "mainwindow.h"
#include <QMenuBar>
#include <QMessageBox>
#include <cmath>
#include <QToolBar>


MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    pcshape = new Shape*[maxShapes];

    resize(800, 600);
    setWindowTitle("Крапка");

    for (int i = 0; i < maxShapes; ++i) {
        pcshape[i] = nullptr;
    }

    setupMenu();
}

MainWindow::~MainWindow() {
    for (int i = 0; i < shapeCount; ++i) {
        delete pcshape[i];
    }
    delete[] pcshape;
}

void MainWindow::setupMenu() {
    //меню файл
    QMenu *fileMenu = menuBar()->addMenu("Файл");
    QAction *actExit = fileMenu->addAction("Вихід");
    connect(actExit, &QAction::triggered, this, &QWidget::close);
    menuBar()->setStyleSheet("QMenuBar { color: black; }");

    //меню об'єкти
    QMenu *objMenu = menuBar()->addMenu("Об'єкти");
    QActionGroup *group = new QActionGroup(this);

    QAction *actPoint = objMenu->addAction("Крапка");
    QAction *actLine = objMenu->addAction("Лінія");
    QAction *actRect = objMenu->addAction("Прямокутник");
    QAction *actEllipse = objMenu->addAction("Еліпс");

    actPoint->setCheckable(true);
    actLine->setCheckable(true);
    actRect->setCheckable(true);
    actEllipse->setCheckable(true);
    actPoint->setChecked(true);

    group->addAction(actPoint);
    group->addAction(actLine);
    group->addAction(actRect);
    group->addAction(actEllipse);

    connect(actPoint, &QAction::triggered, this, [this]() { currentType = PointType; setWindowTitle("Крапка"); });
    connect(actLine, &QAction::triggered, this, [this]() { currentType = LineType; setWindowTitle("Лінія"); });
    connect(actRect, &QAction::triggered, this, [this]() { currentType = RectType; setWindowTitle("Прямокутник"); });
    connect(actEllipse, &QAction::triggered, this, [this]() { currentType = EllipseType; setWindowTitle("Еліпс"); });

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

    actPoint->setIcon(QIcon(":/icons/point.png"));
    actPoint->setToolTip("Крапка");

    actLine->setIcon(QIcon(":/icons/line.png"));
    actLine->setToolTip("Лінія");

    actRect->setIcon(QIcon(":/icons/rect.png"));
    actRect->setToolTip("Прямокутник");

    actEllipse->setIcon(QIcon(":/icons/ellipse.png"));
    actEllipse->setToolTip("Еліпс");
}

void MainWindow::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.fillRect(rect(), Qt::white);

    //вже сторені фігури
    for (int i = 0; i < shapeCount; ++i) {
        if (pcshape[i]) {
            pcshape[i]->draw(&painter);
        }
    }

    //гумовий слід
    if (isDrawing && currentType != PointType) {
        painter.setPen(QPen(Qt::red, 1, Qt::SolidLine));
        painter.setBrush(Qt::NoBrush);

        if (currentType == LineType) {
            LineShape::drawRubber(&painter, startPoint, endPoint);
        }
        else if (currentType == RectType) {
            RectShape::drawRubber(&painter, startPoint, endPoint);
        }
        else if (currentType == EllipseType) {
            EllipseShape::drawRubber(&painter, startPoint, endPoint);
        }
    }
}

void MainWindow::mousePressEvent(QMouseEvent *event) {
    if (shapeCount >= maxShapes) return;
    isDrawing = true;
    startPoint = event->pos();
    endPoint = event->pos();
}

void MainWindow::mouseMoveEvent(QMouseEvent *event) {
    if (isDrawing) {
        endPoint = event->pos();
        update();
    }
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event) {
    if (!isDrawing || shapeCount >= maxShapes) return;

    endPoint = event->pos();
    isDrawing = false;

    //зберігаємо нову фігуру в масив
    if (currentType == PointType) {
        pcshape[shapeCount] = new PointShape(startPoint.x(), startPoint.y());
    }
    else if (currentType == LineType) {
        pcshape[shapeCount] = new LineShape(startPoint.x(), startPoint.y(), endPoint.x(), endPoint.y());
    }
    else if (currentType == RectType) {
        int rx = std::abs(endPoint.x() - startPoint.x());
        int ry = std::abs(endPoint.y() - startPoint.y());
        pcshape[shapeCount++] = new RectShape(startPoint.x(), startPoint.y(), rx, ry);
    }
    else if (currentType == EllipseType) {
        pcshape[shapeCount] = new EllipseShape(startPoint.x(), startPoint.y(), endPoint.x(), endPoint.y());
    }

    shapeCount++;
    update();
}