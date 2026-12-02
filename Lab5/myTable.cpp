#include "myTable.h"
#include <QVBoxLayout>
#include <QHeaderView>

MyTable::MyTable(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Таблиця графічних об'єктів");
    resize(460, 300);

    table = new QTableWidget(0, 5, this);
    table->setHorizontalHeaderLabels({"Назва", "x1", "y1", "x2", "y2"});

    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); //Рівномірно розтягує всі стовпці на всю доступну ширину таблиці
    table->setEditTriggers(QAbstractItemView::NoEditTriggers); //Забороняє редагування вмісту клітинок
    table->setSelectionBehavior(QAbstractItemView::SelectRows); //При кліку на будь-яку клітинку підсвічується весь рядок цілком
    table->setSelectionMode(QAbstractItemView::SingleSelection); //Дозволяє вибрати лише один елемент

    deleteButton = new QPushButton("Видалити вибраний об'єкт", this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(table);
    layout->addWidget(deleteButton);
    setLayout(layout);

    connect(table, &QTableWidget::itemSelectionChanged, this, [this]() {
        emit rowSelected(table->currentRow());
    });

    connect(deleteButton, &QPushButton::clicked, this, [this]() {
        emit rowDeleteRequested(table->currentRow());
    });
}

void MyTable::addRow(const QString &name, int x1, int y1, int x2, int y2) {
    int row = table->rowCount();
    table->insertRow(row); //додаю рядок

    table->setItem(row, 0, new QTableWidgetItem(name));
    table->setItem(row, 1, new QTableWidgetItem(QString::number(x1)));
    table->setItem(row, 2, new QTableWidgetItem(QString::number(y1)));
    table->setItem(row, 3, new QTableWidgetItem(QString::number(x2)));
    table->setItem(row, 4, new QTableWidgetItem(QString::number(y2)));
}

void MyTable::removeRowAt(int index) {
        table->removeRow(index);
}

void MyTable::clearTable() {
    table->setRowCount(0);
}

