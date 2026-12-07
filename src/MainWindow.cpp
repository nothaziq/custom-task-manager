#include "MainWindow.h"

#include <QHeaderView>
#include <QScrollBar>
#include <QString>
#include <QStringList>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTimer>

namespace {

class NumericItem : public QTableWidgetItem {
public:
    NumericItem(const QString &text, double value)
        : QTableWidgetItem(text)
    {
        setData(Qt::UserRole, value);
        setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    }

    bool operator<(const QTableWidgetItem &other) const override
    {
        return data(Qt::UserRole).toDouble() < other.data(Qt::UserRole).toDouble();
    }
};

}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), table(new QTableWidget(this)), timer(new QTimer(this))
{
    setWindowTitle("Custom Task Manager");
    resize(900, 600);

    table->setColumnCount(5);
    table->setHorizontalHeaderLabels(
        QStringList() << "PID" << "Name" << "CPU %" << "Memory" << "State");
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setStretchLastSection(true);
    table->setColumnWidth(0, 80);
    table->setColumnWidth(1, 280);
    table->setColumnWidth(2, 90);
    table->setColumnWidth(3, 120);
    setCentralWidget(table);

    table->setSortingEnabled(true);
    table->sortByColumn(2, Qt::DescendingOrder);

    manager.listProcesses();
    connect(timer, &QTimer::timeout, this, &MainWindow::refresh);
    timer->start(1500);
}

void MainWindow::refresh()
{
    const auto processes = manager.listProcesses();
    const int scrollPosition = table->verticalScrollBar()->value();

    table->setSortingEnabled(false);
    table->setRowCount(static_cast<int>(processes.size()));

    for (std::size_t i = 0; i < processes.size(); ++i) {
        const ProcessInfo &p = processes[i];
        const int row = static_cast<int>(i);

        table->setItem(row, 0, new NumericItem(QString::number(p.pid), p.pid));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(p.name)));
        table->setItem(row, 2, new NumericItem(
            QString::number(p.cpuPercent, 'f', 1) + "%", p.cpuPercent));
        table->setItem(row, 3, new NumericItem(
            QString::number(p.memoryKb / 1024.0, 'f', 1) + " MB", p.memoryKb));
        table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(p.stateText)));
    }

    table->setSortingEnabled(true);
    table->verticalScrollBar()->setValue(scrollPosition);
}
