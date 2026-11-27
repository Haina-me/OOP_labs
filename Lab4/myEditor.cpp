#include "myEditor.h"
#include <QPainter>
#include <QMouseEvent>
#include <cmath>
#include "complexShape.h"

MyEditor::MyEditor(QWidget *parent) : QWidget(parent) {
    pcshape = new Shape*[maxShapes];

    for (int i = 0; i < maxShapes; ++i) {
        pcshape[i] = nullptr;
    }
}

MyEditor::~MyEditor() {
    for (int i = 0; i < shapeCount; ++i) {
        delete pcshape[i];
    }
    delete[] pcshape;
}

void MyEditor::setShapeType(ShapeType type) {
    currentType = type;
}

void MyEditor::paintEvent(QPaintEvent *event) {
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
        painter.setPen(QPen(Qt::red, 2, Qt::DashLine));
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
        else if (currentType == LineWithRoundType) {
            LineWithRoundShape::drawRubber(&painter, startPoint, endPoint);
        }
        else if (currentType == CubeType) {
            CubeShape::drawRubber(&painter, startPoint, endPoint);
        }
    }
}

void MyEditor::mousePressEvent(QMouseEvent *event) {
    if (shapeCount >= maxShapes) return;
    isDrawing = true;
    startPoint = event->pos();
    endPoint = event->pos();
}

void MyEditor::mouseMoveEvent(QMouseEvent *event) {
    if (isDrawing) {
        endPoint = event->pos();
        update();
    }
}

void MyEditor::mouseReleaseEvent(QMouseEvent *event) {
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
    else if (currentType == LineWithRoundType) {
        pcshape[shapeCount] = new LineWithRoundShape(startPoint.x(), startPoint.y(), endPoint.x(), endPoint.y());
    }
    else if (currentType == CubeType) {
        int rx = std::abs(endPoint.x() - startPoint.x());
        int ry = std::abs(endPoint.y() - startPoint.y());
        pcshape[shapeCount] = new CubeShape(startPoint.x(), startPoint.y(), rx, ry);
    };

    shapeCount++;
    update();
}