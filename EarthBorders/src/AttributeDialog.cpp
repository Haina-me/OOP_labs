#include "AttributeDialog.h"
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QPlainTextEdit>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <cmath>

AttributeDialog::AttributeDialog(const Country& country, QWidget* parent)
    : QDialog(parent) {
    setWindowTitle("Атрибути країни: " + country.getName());
    setMinimumWidth(360);

    capitalEdit = new QLineEdit(country.getCapital(), this);

    populationSpin = new QDoubleSpinBox(this);
    populationSpin->setDecimals(0);
    populationSpin->setRange(0.0, 10000000000.0);
    populationSpin->setValue(static_cast<double>(country.getPopulation()));
    populationSpin->setGroupSeparatorShown(true);

    areaSpin = new QDoubleSpinBox(this);
    areaSpin->setDecimals(1);
    areaSpin->setRange(0.0, 50000000.0);
    areaSpin->setSuffix(" км²");
    areaSpin->setValue(country.getArea());
    areaSpin->setGroupSeparatorShown(true);

    noteEdit = new QPlainTextEdit(country.getNote(), this);
    noteEdit->setMaximumHeight(90);

    auto* formLayout = new QFormLayout();
    formLayout->addRow("Столиця:", capitalEdit);
    formLayout->addRow("Населення:", populationSpin);
    formLayout->addRow("Площа:", areaSpin);
    formLayout->addRow("Примітка:", noteEdit);

    auto* buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(formLayout);
    mainLayout->addWidget(buttons);
}

void AttributeDialog::applyTo(Country& country) const {
    country.setCapital(capitalEdit->text().trimmed());
    country.setPopulation(static_cast<qint64>(std::llround(populationSpin->value())));
    country.setArea(areaSpin->value());
    country.setNote(noteEdit->toPlainText().trimmed());
}
