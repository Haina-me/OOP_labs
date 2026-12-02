#ifndef SHAPE_H
#define SHAPE_H

#include <QPainter>

class Shape {
public:
    virtual void draw(QPainter *painter) = 0;
    virtual ~Shape() {}
};

//клас крапка
class PointShape : public Shape {
    int x, y;
public:
    PointShape(int x, int y) : x(x), y(y) {}
    void draw(QPainter *painter)  {
        painter->setPen(QPen(Qt::black, 2));
        painter->drawPoint(x, y);
    }
};

//клас лінія
class LineShape : virtual public Shape {
protected:
    int x1, y1, x2, y2;
    void setLineCoords(int a, int b, int c, int d) {
        x1 = a; y1 = b; x2 = c; y2 = d;
    }
public:
    LineShape(int x1, int y1, int x2, int y2) : x1(x1), y1(y1), x2(x2), y2(y2) {}
    void draw(QPainter *painter)  {
        painter->setPen(QPen(Qt::black, 2, Qt::SolidLine));
        painter->drawLine(x1, y1, x2, y2);
    }

    static void drawRubber(QPainter* painter, const QPoint& start, const QPoint& end) {
        painter->drawLine(start, end);
    }
};

//клас прямокутник
class RectShape : virtual public Shape {
protected:
    int cx, cy, rx, ry;
    void setRectCoords(int a, int b, int c, int d) {
        cx = a; cy = b; rx = c; ry = d;
    }
    QBrush brush = QBrush(QColor(255, 192, 203));
public:
    RectShape(int cx, int cy, int rx, int ry) : cx(cx), cy(cy), rx(rx), ry(ry) {}
    void draw(QPainter *painter)  {
        painter->setPen(QPen(Qt::black, 2, Qt::SolidLine));
        painter->setBrush(brush);
        painter->drawRect(cx - rx, cy - ry, 2 * rx, 2 * ry);
    }

    static void drawRubber(QPainter* painter, const QPoint& start, const QPoint& end) {
        int rx = std::abs(end.x() - start.x());
        int ry = std::abs(end.y() - start.y());
        painter->drawRect(start.x() - rx, start.y() - ry, 2 * rx, 2 * ry);
    }
};

//клас еліпс
class EllipseShape : virtual public Shape {
protected:
    int x1, y1, x2, y2;
    void setEllipseCoords(int a, int b, int c, int d) {
        x1 = a; y1 = b; x2 = c; y2 = d;
    }
public:
    EllipseShape(int x1, int y1, int x2, int y2) : x1(x1), y1(y1), x2(x2), y2(y2) {}
    void draw(QPainter *painter)  {
        painter->setPen(QPen(Qt::black, 2, Qt::SolidLine));
        painter->setBrush(QBrush(Qt::white));
        painter->drawEllipse(QRect(QPoint(x1, y1), QPoint(x2, y2)).normalized());
    }

    static void drawRubber(QPainter* painter, const QPoint& start, const QPoint& end) {
        painter->drawEllipse(QRect(start, end).normalized());
    }
};

#endif // SHAPE_H