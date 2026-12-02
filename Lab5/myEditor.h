
#ifndef LAB4_MYEDITOR_H
#define LAB4_MYEDITOR_H
#include <QWidget>
#include <QMouseEvent>
#include "shape.h"

enum ShapeType { PointType, LineType, RectType, EllipseType, LineWithRoundType, CubeType };

class MyEditor : public QWidget {
    Q_OBJECT
    
    public:
    static MyEditor* getInstance(QWidget *parent = nullptr);
    static void destroyInstance();

    ~MyEditor();

    void setShapeType(ShapeType type);

    //лаб5
    void selectShape(int index);
    void deleteShape(int index);
    void clearShapes();
    void saveToFile(QString fileName);
    void loadFromFile(QString fileName);

    signals:
    void shapeAdded(QString name, int x1, int y1, int x2, int y2);
    void shapeRemoved(int index);
    void shapesCleared();

    private:
    static MyEditor* instance;
    MyEditor(QWidget *parent = nullptr);

    //заборона коп
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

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