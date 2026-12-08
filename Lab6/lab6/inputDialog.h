#ifndef INPUTDIALOG_H
#define INPUTDIALOG_H

#include <QDialog>
#include <QSpinBox>

class InputDialog : public QDialog {
    Q_OBJECT

public:
    InputDialog(QWidget *parent = nullptr);

    int nPoint();
    int xMin();
    int xMax();
    int yMin();
    int yMax();

    void accept();

private:
    QSpinBox *nPointSpin;
    QSpinBox *xMinSpin;
    QSpinBox *xMaxSpin;
    QSpinBox *yMinSpin;
    QSpinBox *yMaxSpin;
};

#endif // INPUTDIALOG_H