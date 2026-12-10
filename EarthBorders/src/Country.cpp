#include "Country.h"
#include <QJsonArray>

Country::Country(const QString& name, const QVector<QPolygonF>& borders)
    : name(name), borders(borders) {}

QString Country::getName() const { return name; }
const QVector<QPolygonF>& Country::getBorders() const { return borders; }

QString Country::getCapital() const { return capital; }
void Country::setCapital(const QString& value) { capital = value; }

qint64 Country::getPopulation() const { return population; }
void Country::setPopulation(qint64 value) { population = value; }

double Country::getArea() const { return area; }
void Country::setArea(double value) { area = value; }

QString Country::getNote() const { return note; }
void Country::setNote(const QString& value) { note = value; }

QJsonObject Country::toJson() const {
    QJsonObject obj;
    obj["name"] = name;
    obj["capital"] = capital;
    obj["population"] = population;
    obj["area"] = area;
    obj["note"] = note;

    QJsonArray bordersArray;
    for (const QPolygonF& polygon : borders) {
        QJsonArray polyArray;
        for (const QPointF& pt : polygon) {
            QJsonArray pointArray;
            pointArray.append(pt.x());
            pointArray.append(pt.y());
            polyArray.append(pointArray);
        }
        bordersArray.append(polyArray);
    }
    obj["borders"] = bordersArray;

    return obj;
}

Country Country::fromJson(const QJsonObject& obj) {
    QVector<QPolygonF> parsedBorders;
    QJsonArray bordersArray = obj["borders"].toArray();

    for (const QJsonValue& polyVal : bordersArray) {
        QPolygonF polygon;
        for (const QJsonValue& ptVal : polyVal.toArray()) {
            QJsonArray coords = ptVal.toArray();
            if (coords.size() >= 2) {
                polygon.append(QPointF(coords[0].toDouble(), coords[1].toDouble()));
            }
        }
        if (!polygon.isEmpty()) {
            parsedBorders.append(polygon);
        }
    }

    Country country(obj["name"].toString(), parsedBorders);
    country.setCapital(obj["capital"].toString());
    country.setPopulation(obj["population"].toInteger());
    country.setArea(obj["area"].toDouble());
    country.setNote(obj["note"].toString());
    return country;
}
