#ifndef COUNTRY_H
#define COUNTRY_H

#include <QString>
#include <QVector>
#include <QPolygonF>
#include <QJsonObject>

class Country {
public:
    Country() = default;
    Country(const QString& name, const QVector<QPolygonF>& borders);

    QString getName() const;
    const QVector<QPolygonF>& getBorders() const;

    QString getCapital() const;
    void setCapital(const QString& value);

    qint64 getPopulation() const;
    void setPopulation(qint64 value);

    double getArea() const;
    void setArea(double value);

    QString getNote() const;
    void setNote(const QString& value);

    QJsonObject toJson() const;
    static Country fromJson(const QJsonObject& obj);

private:
    QString name;
    QVector<QPolygonF> borders;
    QString capital;
    qint64 population = 0;
    double area = 0.0;
    QString note;
};

#endif // COUNTRY_H
