#ifndef WORLDMAP_H
#define WORLDMAP_H

#include "Country.h"
#include <QString>
#include <QVector>
#include <QPointF>

class WorldMap {
public:
    bool loadFromFile(const QString& filePath);
    bool saveToFile(const QString& filePath) const;

    int count() const;
    const QVector<Country>& getCountries() const;

    Country* getCountry(int index);
    const Country* getCountry(int index) const;

    int findCountryAt(const QPointF& geoPoint) const;

private:
    QVector<Country> countries;
};

#endif // WORLDMAP_H
