#pragma once

#include <QMainWindow>

#include "ProcessManager.h"

class QLineEdit;
class QPushButton;
class QTableWidget;
class QTimer;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void refresh();
    void applyFilter();
    void killSelected();

private:
    int selectedRow() const;
    void selectPid(int pid);

    QLineEdit *searchBox;
    QTableWidget *table;
    QPushButton *killButton;
    QTimer *timer;
    ProcessManager manager;
};
