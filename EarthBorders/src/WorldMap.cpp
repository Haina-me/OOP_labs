#include "WorldMap.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

bool WorldMap::loadFromFile(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }

    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &error);
    if (error.error != QJsonParseError::NoError || !doc.isObject()) {
        return false;
    }

    countries.clear();
    QJsonArray array = doc.object()["countries"].toArray();
    for (const QJsonValue& val : array) {
        if (val.isObject()) {
            countries.append(Country::fromJson(val.toObject()));
        }
    }

    return true;
}

bool WorldMap::saveToFile(const QString& filePath) const {
    QJsonArray array;
    for (const Country& country : countries) {
        array.append(country.toJson());
    }

    QJsonObject root;
    root["countries"] = array;

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    return true;
}

int WorldMap::count() const {
    return static_cast<int>(countries.size());
}

const QVector<Country>& WorldMap::getCountries() const {
    return countries;
}

Country* WorldMap::getCountry(int index) {
    if (index < 0 || index >= countries.size()) {
        return nullptr;
    }
    return &countries[index];
}

const Country* WorldMap::getCountry(int index) const {
    if (index < 0 || index >= countries.size()) {
        return nullptr;
    }
    return &countries[index];
}

int WorldMap::findCountryAt(const QPointF& geoPoint) const {
    for (int i = 0; i < countries.size(); ++i) {
        for (const QPolygonF& polygon : countries[i].getBorders()) {
            if (polygon.containsPoint(geoPoint, Qt::OddEvenFill)) {
                return i;
            }
        }
    }
    return -1;
}
