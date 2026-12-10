#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "WorldMap.h"
#include "MapWidget.h"
#include <QMainWindow>
#include <QString>

class QTableWidget;
class QLabel;
class QPushButton;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onMapCountrySelected(int index);
    void onTableSelectionChanged();
    void onEditAttributes();
    void onSaveData();

private:
    void setupUi();
    void setupMenu();
    void loadMapData();
    void populateTable();
    void updateTableRow(int row);
    void updateInfoPanel(int index);

    WorldMap worldMap;
    QString dataFilePath;

    MapWidget* mapWidget = nullptr;
    QTableWidget* tableWidget = nullptr;
    QLabel* noteLabel = nullptr;
    QPushButton* editButton = nullptr;
    QPushButton* saveButton = nullptr;
};

#endif // MAINWINDOW_H
