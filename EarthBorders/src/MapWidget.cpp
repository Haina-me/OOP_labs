#include "MapWidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QFont>

MapWidget::MapWidget(WorldMap* map, QWidget* parent)
    : QWidget(parent), worldMap(map) {
    setMinimumSize(640, 340);
}

void MapWidget::setSelectedIndex(int index) {
    if (selectedIndex != index) {
        selectedIndex = index;
        update();
    }
}

int MapWidget::getSelectedIndex() const {
    return selectedIndex;
}

QRectF MapWidget::getMapRect() const {
    const double margin = 12.0;
    double availW = width() - 2.0 * margin;
    double availH = height() - 2.0 * margin;

    double mapW = availW;
    double mapH = mapW / 2.0;

    if (mapH > availH) {
        mapH = availH;
        mapW = mapH * 2.0;
    }

    double left = (width() - mapW) / 2.0;
    double top = (height() - mapH) / 2.0;
    return QRectF(left, top, mapW, mapH);
}

QPointF MapWidget::geoToScreen(const QPointF& geo, const QRectF& rect) const {
    double x = rect.left() + (geo.x() + 180.0) / 360.0 * rect.width();
    double y = rect.top() + (90.0 - geo.y()) / 180.0 * rect.height();
    return QPointF(x, y);
}

QPointF MapWidget::screenToGeo(const QPointF& pos, const QRectF& rect) const {
    double lon = (pos.x() - rect.left()) / rect.width() * 360.0 - 180.0;
    double lat = 90.0 - (pos.y() - rect.top()) / rect.height() * 180.0;
    return QPointF(lon, lat);
}

void MapWidget::paintEvent(QPaintEvent* /*event*/) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // Фон навколо карти
    painter.fillRect(rect(), QColor(235, 238, 242));

    QRectF mapRect = getMapRect();

    // Океан
    painter.fillRect(mapRect, QColor(196, 224, 249));

    // Координатна сітка (крок 30 градусів)
    painter.setPen(QPen(QColor(165, 200, 230), 1, Qt::DotLine));
    for (int lon = -150; lon <= 150; lon += 30) {
        QPointF p1 = geoToScreen(QPointF(lon, 90), mapRect);
        QPointF p2 = geoToScreen(QPointF(lon, -90), mapRect);
        painter.drawLine(p1, p2);
    }
    for (int lat = -60; lat <= 60; lat += 30) {
        QPointF p1 = geoToScreen(QPointF(-180, lat), mapRect);
        QPointF p2 = geoToScreen(QPointF(180, lat), mapRect);
        painter.drawLine(p1, p2);
    }

    // Екватор і нульовий меридіан
    painter.setPen(QPen(QColor(135, 175, 210), 1, Qt::DashLine));
    painter.drawLine(geoToScreen(QPointF(-180, 0), mapRect),
                     geoToScreen(QPointF(180, 0), mapRect));
    painter.drawLine(geoToScreen(QPointF(0, 90), mapRect),
                     geoToScreen(QPointF(0, -90), mapRect));

    if (!worldMap) {
        return;
    }

    // Малювання кордонів країн
    const auto& countries = worldMap->getCountries();
    for (int i = 0; i < countries.size(); ++i) {
        bool isSelected = (i == selectedIndex);

        if (isSelected) {
            painter.setBrush(QColor(255, 204, 102));
            painter.setPen(QPen(QColor(180, 90, 0), 2.0));
        } else {
            painter.setBrush(QColor(214, 232, 193));
            painter.setPen(QPen(QColor(80, 105, 80), 1.2));
        }

        for (const QPolygonF& geoPoly : countries[i].getBorders()) {
            QPolygonF screenPoly;
            screenPoly.reserve(geoPoly.size());
            for (const QPointF& pt : geoPoly) {
                screenPoly.append(geoToScreen(pt, mapRect));
            }
            painter.drawPolygon(screenPoly);
        }
    }

    // Підпис вибраної країни
    if (const Country* selected = worldMap->getCountry(selectedIndex)) {
        if (!selected->getBorders().isEmpty()) {
            QPointF centerGeo = selected->getBorders().first().boundingRect().center();
            QPointF labelPos = geoToScreen(centerGeo, mapRect);

            QFont font = painter.font();
            font.setBold(true);
            painter.setFont(font);
            painter.setPen(QColor(40, 40, 40));
            painter.drawText(labelPos + QPointF(-30, 5), selected->getName());
        }
    }

    // Рамка карти
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(QColor(90, 110, 130), 1.5));
    painter.drawRect(mapRect);
}

void MapWidget::mousePressEvent(QMouseEvent* event) {
    if (!worldMap || event->button() != Qt::LeftButton) {
        return;
    }

    QRectF mapRect = getMapRect();
    if (!mapRect.contains(event->position())) {
        return;
    }

    QPointF geo = screenToGeo(event->position(), mapRect);
    int index = worldMap->findCountryAt(geo);
    setSelectedIndex(index);
    emit countrySelected(index);
}

void MapWidget::mouseDoubleClickEvent(QMouseEvent* event) {
    if (!worldMap || event->button() != Qt::LeftButton) {
        return;
    }

    QRectF mapRect = getMapRect();
    if (!mapRect.contains(event->position())) {
        return;
    }

    QPointF geo = screenToGeo(event->position(), mapRect);
    int index = worldMap->findCountryAt(geo);
    if (index >= 0) {
        setSelectedIndex(index);
        emit countrySelected(index);
        emit countryDoubleClicked(index);
    }
}
