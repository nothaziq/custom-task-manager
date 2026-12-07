#pragma once

#include <QMainWindow>

#include "ProcessManager.h"
#include "SystemStats.h"

class QLabel;
class QLineEdit;
class QProgressBar;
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
    void updateSummary(int processCount);

    QProgressBar *cpuBar;
    QProgressBar *ramBar;
    QLabel *countLabel;
    QLineEdit *searchBox;
    QTableWidget *table;
    QPushButton *killButton;
    QTimer *timer;
    ProcessManager manager;
    SystemStats stats;
};
