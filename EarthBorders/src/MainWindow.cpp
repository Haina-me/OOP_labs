#include "MainWindow.h"
#include "AttributeDialog.h"
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QMenuBar>
#include <QStatusBar>
#include <QMessageBox>
#include <QCoreApplication>
#include <QSignalBlocker>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("Карта кордонів країн світу");
    resize(1200, 620);

    dataFilePath = QCoreApplication::applicationDirPath() + "/data/countries.json";

    setupUi();
    setupMenu();
    loadMapData();
}

void MainWindow::setupUi() {
    auto* central = new QWidget(this);
    auto* mainLayout = new QHBoxLayout(central);

    mapWidget = new MapWidget(&worldMap, this);

    tableWidget = new QTableWidget(this);
    tableWidget->setColumnCount(4);
    tableWidget->setHorizontalHeaderLabels({"Країна", "Столиця", "Населення", "Площа (км²)"});
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);

    noteLabel = new QLabel("Оберіть країну на карті або в таблиці.", this);
    noteLabel->setWordWrap(true);
    noteLabel->setFrameShape(QFrame::StyledPanel);
    noteLabel->setContentsMargins(8, 8, 8, 8);

    editButton = new QPushButton("Редагувати атрибути", this);
    editButton->setEnabled(false);

    saveButton = new QPushButton("Зберегти у файл", this);

    auto* buttonsLayout = new QHBoxLayout();
    buttonsLayout->addWidget(editButton);
    buttonsLayout->addWidget(saveButton);

    auto* rightPanel = new QVBoxLayout();
    rightPanel->addWidget(tableWidget, 1);
    rightPanel->addWidget(noteLabel);
    rightPanel->addLayout(buttonsLayout);

    mainLayout->addWidget(mapWidget, 3);
    mainLayout->addLayout(rightPanel, 2);
    setCentralWidget(central);

    connect(mapWidget, &MapWidget::countrySelected, this, &MainWindow::onMapCountrySelected);
    connect(mapWidget, &MapWidget::countryDoubleClicked, this, [this](int index) {
        onMapCountrySelected(index);
        onEditAttributes();
    });
    connect(tableWidget, &QTableWidget::itemSelectionChanged, this, &MainWindow::onTableSelectionChanged);
    connect(tableWidget, &QTableWidget::cellDoubleClicked, this, [this](int, int) {
        onEditAttributes();
    });
    connect(editButton, &QPushButton::clicked, this, &MainWindow::onEditAttributes);
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::onSaveData);
}

void MainWindow::setupMenu() {
    QMenu* fileMenu = menuBar()->addMenu("Файл");

    QAction* saveAction = fileMenu->addAction("Зберегти");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveData);

    fileMenu->addSeparator();

    QAction* exitAction = fileMenu->addAction("Вихід");
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
}

void MainWindow::loadMapData() {
    if (!worldMap.loadFromFile(dataFilePath)) {
        QMessageBox::warning(this, "Помилка завантаження",
                             "Не вдалося відкрити файл даних:\n" + dataFilePath);
        return;
    }

    populateTable();
    mapWidget->update();
    statusBar()->showMessage(QString("Завантажено країн: %1").arg(worldMap.count()));
}

void MainWindow::populateTable() {
    QSignalBlocker blocker(tableWidget);
    tableWidget->setRowCount(worldMap.count());

    for (int i = 0; i < worldMap.count(); ++i) {
        updateTableRow(i);
    }
}

void MainWindow::updateTableRow(int row) {
    const Country* country = worldMap.getCountry(row);
    if (!country) {
        return;
    }

    tableWidget->setItem(row, 0, new QTableWidgetItem(country->getName()));
    tableWidget->setItem(row, 1, new QTableWidgetItem(country->getCapital()));
    tableWidget->setItem(row, 2, new QTableWidgetItem(QString::number(country->getPopulation())));
    tableWidget->setItem(row, 3, new QTableWidgetItem(QString::number(country->getArea(), 'f', 1)));
}

void MainWindow::updateInfoPanel(int index) {
    const Country* country = worldMap.getCountry(index);
    if (!country) {
        noteLabel->setText("Оберіть країну на карті або в таблиці.");
        editButton->setEnabled(false);
        return;
    }

    QString noteText = country->getNote().isEmpty() ? "немає" : country->getNote();
    noteLabel->setText(QString("<b>%1</b><br>Примітка: %2")
                           .arg(country->getName(), noteText));
    editButton->setEnabled(true);
}

void MainWindow::onMapCountrySelected(int index) {
    QSignalBlocker blocker(tableWidget);
    if (index >= 0 && index < tableWidget->rowCount()) {
        tableWidget->selectRow(index);
    } else {
        tableWidget->clearSelection();
    }
    updateInfoPanel(index);
}

void MainWindow::onTableSelectionChanged() {
    int row = tableWidget->currentRow();
    if (tableWidget->selectedItems().isEmpty()) {
        row = -1;
    }
    mapWidget->setSelectedIndex(row);
    updateInfoPanel(row);
}

void MainWindow::onEditAttributes() {
    int index = mapWidget->getSelectedIndex();
    Country* country = worldMap.getCountry(index);
    if (!country) {
        return;
    }

    AttributeDialog dialog(*country, this);
    if (dialog.exec() == QDialog::Accepted) {
        dialog.applyTo(*country);
        updateTableRow(index);
        updateInfoPanel(index);
        statusBar()->showMessage("Атрибути оновлено для: " + country->getName(), 3000);
    }
}

void MainWindow::onSaveData() {
    if (worldMap.saveToFile(dataFilePath)) {
        statusBar()->showMessage("Дані збережено у " + dataFilePath, 3000);
    } else {
        QMessageBox::warning(this, "Помилка збереження",
                             "Не вдалося зберегти файл:\n" + dataFilePath);
    }
}
