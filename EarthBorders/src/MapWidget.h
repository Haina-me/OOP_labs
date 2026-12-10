#ifndef MAPWIDGET_H
#define MAPWIDGET_H

#include "WorldMap.h"
#include <QWidget>
#include <QRectF>
#include <QPointF>

class MapWidget : public QWidget {
    Q_OBJECT

public:
    explicit MapWidget(WorldMap* map, QWidget* parent = nullptr);

    void setSelectedIndex(int index);
    int getSelectedIndex() const;

    signals:
        void countrySelected(int index);
    void countryDoubleClicked(int index);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;

private:
    QRectF getMapRect() const;
    QPointF geoToScreen(const QPointF& geo, const QRectF& rect) const;
    QPointF screenToGeo(const QPointF& pos, const QRectF& rect) const;

    WorldMap* worldMap = nullptr;
    int selectedIndex = -1;
};

#endif // MAPWIDGET_H
