
#ifndef LAB4_COMPLEXSHAPE_H
#define LAB4_COMPLEXSHAPE_H

#include "shape.h"

class LineWithRoundShape : public LineShape, public EllipseShape {
    static const int radiusRound = 10;

public:
    LineWithRoundShape(int x1, int y1, int x2, int y2) : LineShape(x1, y1, x2, y2), EllipseShape(x1, y1, x2, y2) {}

    QString getName() { return "Лінія+круг"; }
    void getCoords(int &ox1, int &oy1, int &ox2, int &oy2) {
        LineShape::getCoords(ox1, oy1, ox2, oy2);
    }

    void draw(QPainter *painter) {
        LineShape::draw(painter);

        setEllipseCoords(LineShape::x1-radiusRound, LineShape::y1-radiusRound, LineShape::x1+radiusRound, LineShape::y1+radiusRound);
        EllipseShape::draw(painter);

        setEllipseCoords(LineShape::x2-radiusRound, LineShape::y2-radiusRound, LineShape::x2+radiusRound, LineShape::y2+radiusRound);
        EllipseShape::draw(painter);
    }

    static void drawRubber(QPainter *painter, const QPointF &start, const QPointF &end) {
        painter->drawLine(start, end);
        painter->drawEllipse(start, radiusRound, radiusRound);
        painter->drawEllipse(end, radiusRound, radiusRound);
    }

};

class CubeShape : public LineShape, public RectShape {

public:
    CubeShape(int cx, int cy, int rx, int ry) : RectShape(cx, cy, rx, ry), LineShape(cx, cy, rx, ry) {}

    QString getName() { return "Куб"; }
    void getCoords(int &ox1, int &oy1, int &ox2, int &oy2) {
        RectShape::getCoords(ox1, oy1, ox2, oy2);
    }

    void draw(QPainter *painter) {
        int origCx = cx;
        int origCy = cy;
        int dx = rx / 2;
        int dy = -ry / 2;

        int left = origCx - rx;
        int right = origCx + rx;
        int top = origCy - ry;
        int bottom = origCy + ry;

        QPolygon contour;
        contour << QPoint(left, top)
                << QPoint(left + dx, top + dy)
                << QPoint(right + dx, top + dy)
                << QPoint(right + dx, bottom + dy)
                << QPoint(right, bottom)
                << QPoint(left, bottom);

        painter->setPen(Qt::NoPen);
        painter->setBrush(QBrush(QColor(255, 192, 203)));
        painter->drawPolygon(contour);

        useFill = false;
        RectShape::draw(painter);
        setRectCoords(origCx + dx, origCy + dy, rx, ry);
        RectShape::draw(painter);
        setRectCoords(origCx, origCy, rx, ry);
        useFill = true;

        setLineCoords(left, top, left + dx, top + dy);
        LineShape::draw(painter);

        setLineCoords(right, top, right + dx, top + dy);
        LineShape::draw(painter);

        setLineCoords(left, bottom, left + dx, bottom + dy);
        LineShape::draw(painter);

        setLineCoords(right, bottom, right + dx, bottom + dy);
        LineShape::draw(painter);
    }

    static void drawRubber(QPainter* painter, const QPoint& start, const QPoint& end) {
        int rx = std::abs(end.x() - start.x());
        int ry = std::abs(end.y() - start.y());
        int dx = rx / 2;
        int dy = -ry / 2;

        int left = start.x() - rx;
        int right = start.x() + rx;
        int top = start.y() - ry;
        int bottom = start.y() + ry;

        painter->drawRect(left, top, 2 * rx, 2 * ry);
        painter->drawRect(left + dx, top + dy, 2 * rx, 2 * ry);

        painter->drawLine(left, top, left + dx, top + dy);
        painter->drawLine(right, top, right + dx, top + dy);
        painter->drawLine(left, bottom, left + dx, bottom + dy);
        painter->drawLine(right, bottom, right + dx, bottom + dy);
    }

};
#endif //LAB4_COMPLEXSHAPE_H
