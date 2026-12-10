#ifndef ATTRIBUTEDIALOG_H
#define ATTRIBUTEDIALOG_H

#include "Country.h"
#include <QDialog>

class QLineEdit;
class QDoubleSpinBox;
class QPlainTextEdit;

class AttributeDialog : public QDialog {
    Q_OBJECT

public:
    explicit AttributeDialog(const Country& country, QWidget* parent = nullptr);

    void applyTo(Country& country) const;

private:
    QLineEdit* capitalEdit = nullptr;
    QDoubleSpinBox* populationSpin = nullptr;
    QDoubleSpinBox* areaSpin = nullptr;
    QPlainTextEdit* noteEdit = nullptr;
};

#endif // ATTRIBUTEDIALOG_H
