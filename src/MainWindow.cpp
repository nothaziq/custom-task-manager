#include "MainWindow.h"

#include <QHeaderView>
#include <QLineEdit>
#include <QScrollBar>
#include <QString>
#include <QStringList>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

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
    : QMainWindow(parent),
      searchBox(new QLineEdit(this)),
      table(new QTableWidget(this)),
      timer(new QTimer(this))
{
    setWindowTitle("Custom Task Manager");
    resize(900, 600);

    searchBox->setPlaceholderText("Search by name or PID...");
    searchBox->setClearButtonEnabled(true);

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

    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);
    layout->addWidget(searchBox);
    layout->addWidget(table);
    setCentralWidget(central);

    table->setSortingEnabled(true);
    table->sortByColumn(2, Qt::DescendingOrder);

    connect(searchBox, &QLineEdit::textChanged, this, &MainWindow::applyFilter);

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
    applyFilter();
    table->verticalScrollBar()->setValue(scrollPosition);
}

void MainWindow::applyFilter()
{
    const QString text = searchBox->text().trimmed();

    for (int row = 0; row < table->rowCount(); ++row) {
        const QString pid = table->item(row, 0)->text();
        const QString name = table->item(row, 1)->text();

        const bool matches = text.isEmpty() ||
                             pid.contains(text) ||
                             name.contains(text, Qt::CaseInsensitive);
        table->setRowHidden(row, !matches);
    }
}
