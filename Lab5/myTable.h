
#ifndef LAB5_MYTABLE_H
#define LAB5_MYTABLE_H

#include <QDialog>
#include <QTableWidget>
#include <QPushButton>
#include <QCloseEvent>

class MyTable : public QDialog {
    Q_OBJECT

private:
    QTableWidget *table;
    QPushButton *deleteButton;

public:
    MyTable(QWidget *parent = nullptr);

    void addRow(const QString &name, int x1, int y1, int x2, int y2);
    void removeRowAt(int index);
    void clearTable();

    signals:
    void rowSelected(int index); //виділення фігури
    void rowDeleteRequested(int index); //видалення фігури

};



#endif //LAB5_MYTABLE_H
