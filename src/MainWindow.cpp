#include "MainWindow.h"

#include <QHeaderView>
#include <QString>
#include <QStringList>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTimer>

namespace {

QTableWidgetItem *makeItem(const QString &text, bool alignRight)
{
    auto *item = new QTableWidgetItem(text);
    if (alignRight) {
        item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    }
    return item;
}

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

    manager.listProcesses();
    connect(timer, &QTimer::timeout, this, &MainWindow::refresh);
    timer->start(1500);
}

void MainWindow::refresh()
{
    const auto processes = manager.listProcesses();

    table->setRowCount(static_cast<int>(processes.size()));
    for (std::size_t i = 0; i < processes.size(); ++i) {
        const ProcessInfo &p = processes[i];
        const int row = static_cast<int>(i);

        table->setItem(row, 0, makeItem(QString::number(p.pid), true));
        table->setItem(row, 1, makeItem(QString::fromStdString(p.name), false));
        table->setItem(row, 2, makeItem(QString::number(p.cpuPercent, 'f', 1) + "%", true));
        table->setItem(row, 3, makeItem(QString::number(p.memoryKb / 1024.0, 'f', 1) + " MB", true));
        table->setItem(row, 4, makeItem(QString::fromStdString(p.stateText), false));
    }
}
