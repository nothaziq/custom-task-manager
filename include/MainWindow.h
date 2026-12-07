#pragma once

#include <QMainWindow>

#include "ProcessManager.h"

class QLineEdit;
class QTableWidget;
class QTimer;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void refresh();
    void applyFilter();

private:
    QLineEdit *searchBox;
    QTableWidget *table;
    QTimer *timer;
    ProcessManager manager;
};
