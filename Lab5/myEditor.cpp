#include "myEditor.h"
#include <QPainter>
#include <QMouseEvent>
#include <cmath>
#include <QFile>
#include <QTextStream>
#include "complexShape.h"

MyEditor* MyEditor::instance = nullptr;

MyEditor* MyEditor::getInstance(QWidget *parent) {
    if (instance == nullptr) {
        instance = new MyEditor(parent);
    }
    return instance;
}

void MyEditor::destroyInstance() {
    if (instance != nullptr) {
        delete instance;
        instance = nullptr;
    }
}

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
        pcshape[shapeCount] = new RectShape(startPoint.x(), startPoint.y(), rx, ry);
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

    //лаб5
    Shape *lastShape = pcshape[shapeCount - 1];
    int x1, y1, x2, y2;
    lastShape->getCoords(x1, y1, x2, y2);
    emit shapeAdded(lastShape->getName(), x1, y1, x2, y2);

    update();
}

//лаба5--------------------------------------------------------

//підсвічування вибраної фігури
void MyEditor::selectShape(int index) {
    for (int i = 0; i < shapeCount; i++) {
        pcshape[i]->setSelected(i == index);
    }
    update();
}

//видалення фігури за індексом
void MyEditor::deleteShape(int index) {
    if (index < 0 || index >= shapeCount) return;

    delete pcshape[index];
    for (int i = index; i < shapeCount - 1; i++) {
        pcshape[i] = pcshape[i + 1];
    }
    shapeCount--;

    emit shapeRemoved(index);
    update();
}

//повне очищення масиву
void MyEditor::clearShapes() {
    for (int i = 0; i < shapeCount; i++) {
        delete pcshape[i];
    }
    shapeCount = 0;
    emit shapesCleared();
    update();
}

// збереження усіх фігур у CSV
void MyEditor::saveToFile(QString fileName) {
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;

    QTextStream out(&file);
    for (int i = 0; i < shapeCount; i++) {
        int x1, y1, x2, y2;
        pcshape[i]->getCoords(x1, y1, x2, y2);
        out << pcshape[i]->getName() << ","
            << x1 << "," << y1 << "," << x2 << "," << y2 << "\n";
    }
}

//завантаження фігур із CSV
void MyEditor::loadFromFile(QString fileName) {
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    clearShapes();

    QTextStream in(&file);
    while (!in.atEnd() && shapeCount < maxShapes) {
        QStringList parts = in.readLine().split(",");
        if (parts.size() != 5) continue;

        QString name = parts[0];
        int x1 = parts[1].toInt();
        int y1 = parts[2].toInt();
        int x2 = parts[3].toInt();
        int y2 = parts[4].toInt();

        Shape *shape = nullptr;

        if (name == "Точка") {
            shape = new PointShape(x1, y1);
        } else if (name == "Лінія") {
            shape = new LineShape(x1, y1, x2, y2);
        } else if (name == "Еліпс") {
            shape = new EllipseShape(x1, y1, x2, y2);
        } else if (name == "Лінія з кружечками") {
            shape = new LineWithRoundShape(x1, y1, x2, y2);
        } else if (name == "Прямокутник") {
            shape = new RectShape((x1 + x2) / 2, (y1 + y2) / 2, (x2 - x1) / 2, (y2 - y1) / 2);
        } else if (name == "Куб") {
            shape = new CubeShape((x1 + x2) / 2, (y1 + y2) / 2, (x2 - x1) / 2, (y2 - y1) / 2);
        }

        if (shape != nullptr) {
            pcshape[shapeCount++] = shape;
            emit shapeAdded(name, x1, y1, x2, y2);
        }
    }

    update();
}