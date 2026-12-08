#include "inputDialog.h"
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QMessageBox>

InputDialog::InputDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Параметри генерації");

    nPointSpin = new QSpinBox(this);
    nPointSpin->setRange(1, 1000);
    nPointSpin->setValue(10);

    xMinSpin = new QSpinBox(this);
    xMinSpin->setRange(-10000, 10000);
    xMinSpin->setValue(-10);

    xMaxSpin = new QSpinBox(this);
    xMaxSpin->setRange(-10000, 10000);
    xMaxSpin->setValue(10);

    yMinSpin = new QSpinBox(this);
    yMinSpin->setRange(-10000, 10000);
    yMinSpin->setValue(-50);

    yMaxSpin = new QSpinBox(this);
    yMaxSpin->setRange(-10000, 10000);
    yMaxSpin->setValue(50);

    QFormLayout *layout = new QFormLayout(this);
    layout->addRow("Кількість точок (nPoint):", nPointSpin);
    layout->addRow("Мінімальний X (xMin):", xMinSpin);
    layout->addRow("Максимальний X (xMax):", xMaxSpin);
    layout->addRow("Мінімальний Y (yMin):", yMinSpin);
    layout->addRow("Максимальний Y (yMax):", yMaxSpin);

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    layout->addRow(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, &InputDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

int InputDialog::nPoint() { return nPointSpin->value(); }
int InputDialog::xMin()   { return xMinSpin->value(); }
int InputDialog::xMax()   { return xMaxSpin->value(); }
int InputDialog::yMin()   { return yMinSpin->value(); }
int InputDialog::yMax()   { return yMaxSpin->value(); }

void InputDialog::accept() {
    if (xMin() >= xMax() || yMin() >= yMax()) {
        QMessageBox::warning(this, "Помилка", "Мінімальне значення має бути меншим за максимальне");
        return;
    }
    QDialog::accept();
}