
#ifndef LAB4_MYEDITOR_H
#define LAB4_MYEDITOR_H
#include <QWidget>
#include <QMouseEvent>
#include "shape.h"

enum ShapeType { PointType, LineType, RectType, EllipseType, LineWithRoundType, CubeType };

class MyEditor : public QWidget {
    Q_OBJECT
    public:
    MyEditor(QWidget *parent = nullptr);
    ~MyEditor();

    void setShapeType(ShapeType type);

    private:
    void paintEvent(QPaintEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);

    ShapeType currentType = PointType;

    static const int maxShapes = 121;
    Shape** pcshape;
    int shapeCount = 0;

    bool isDrawing = false;
    QPoint startPoint;
    QPoint endPoint;
};

#endif //LAB4_MYEDITOR_H