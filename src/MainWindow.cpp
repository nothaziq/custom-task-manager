#include "MainWindow.h"

#include <signal.h>
#include <sys/types.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QScrollBar>
#include <QStatusBar>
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

QProgressBar *makeBar(QWidget *parent)
{
    auto *bar = new QProgressBar(parent);
    bar->setRange(0, 100);
    bar->setValue(0);
    bar->setMinimumWidth(180);
    return bar;
}

}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      cpuBar(makeBar(this)),
      ramBar(makeBar(this)),
      countLabel(new QLabel("0 processes", this)),
      searchBox(new QLineEdit(this)),
      table(new QTableWidget(this)),
      killButton(new QPushButton("Kill Process", this)),
      timer(new QTimer(this))
{
    setWindowTitle("Custom Task Manager");
    resize(1000, 650);

    killButton->setObjectName("killButton");
    cpuBar->setFormat("0.0%");
    ramBar->setFormat("0 / 0 GB");

    searchBox->setPlaceholderText("Search by name or PID...");
    searchBox->setClearButtonEnabled(true);

    table->setColumnCount(5);
    table->setHorizontalHeaderLabels(
        QStringList() << "PID" << "Name" << "CPU %" << "Memory" << "State");
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->setShowGrid(false);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setStretchLastSection(true);
    table->setColumnWidth(0, 80);
    table->setColumnWidth(1, 300);
    table->setColumnWidth(2, 90);
    table->setColumnWidth(3, 120);

    auto *summary = new QHBoxLayout();
    summary->addWidget(new QLabel("CPU", this));
    summary->addWidget(cpuBar);
    summary->addSpacing(16);
    summary->addWidget(new QLabel("RAM", this));
    summary->addWidget(ramBar);
    summary->addStretch();
    summary->addWidget(countLabel);

    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);
    layout->addLayout(summary);
    layout->addWidget(searchBox);
    layout->addWidget(table);
    layout->addWidget(killButton);
    setCentralWidget(central);

    table->setSortingEnabled(true);
    table->sortByColumn(2, Qt::DescendingOrder);

    connect(searchBox, &QLineEdit::textChanged, this, &MainWindow::applyFilter);
    connect(killButton, &QPushButton::clicked, this, &MainWindow::killSelected);

    manager.listProcesses();
    stats.read();
    connect(timer, &QTimer::timeout, this, &MainWindow::refresh);
    timer->start(1500);
}

void MainWindow::refresh()
{
    const auto processes = manager.listProcesses();
    const int scrollPosition = table->verticalScrollBar()->value();

    int selectedPid = -1;
    const int oldRow = selectedRow();
    if (oldRow >= 0) {
        selectedPid = table->item(oldRow, 0)->text().toInt();
    }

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

    if (selectedPid > 0) {
        selectPid(selectedPid);
    }
    table->verticalScrollBar()->setValue(scrollPosition);

    updateSummary(static_cast<int>(processes.size()));
}

void MainWindow::updateSummary(int processCount)
{
    const SystemSnapshot s = stats.read();

    cpuBar->setValue(static_cast<int>(s.cpuPercent + 0.5));
    cpuBar->setFormat(QString::number(s.cpuPercent, 'f', 1) + "%");

    const double usedGb = s.memUsedKb / 1024.0 / 1024.0;
    const double totalGb = s.memTotalKb / 1024.0 / 1024.0;
    const int ramPercent = s.memTotalKb > 0
        ? static_cast<int>(100.0 * s.memUsedKb / s.memTotalKb + 0.5) : 0;
    ramBar->setValue(ramPercent);
    ramBar->setFormat(QString("%1 / %2 GB").arg(usedGb, 0, 'f', 1).arg(totalGb, 0, 'f', 1));

    countLabel->setText(QString("%1 processes").arg(processCount));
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

int MainWindow::selectedRow() const
{
    const auto rows = table->selectionModel()->selectedRows();
    if (rows.isEmpty()) {
        return -1;
    }
    return rows.first().row();
}

void MainWindow::selectPid(int pid)
{
    for (int row = 0; row < table->rowCount(); ++row) {
        if (table->item(row, 0)->text().toInt() == pid) {
            table->selectRow(row);
            return;
        }
    }
}

void MainWindow::killSelected()
{
    const int row = selectedRow();
    if (row < 0) {
        QMessageBox::information(this, "Kill Process", "Select a process first.");
        return;
    }

    const int pid = table->item(row, 0)->text().toInt();
    const QString name = table->item(row, 1)->text();

    if (pid == 1 || pid == static_cast<int>(getpid())) {
        QMessageBox::warning(this, "Kill Process",
                             "This process (init or this program) is protected.");
        return;
    }

    const auto answer = QMessageBox::question(
        this, "Kill Process",
        QString("Send SIGTERM to %1 (PID %2)?").arg(name).arg(pid),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes) {
        return;
    }

    if (::kill(pid, SIGTERM) == 0) {
        statusBar()->showMessage(
            QString("Sent SIGTERM to %1 (PID %2)").arg(name).arg(pid), 4000);
    } else if (errno == EPERM) {
        QMessageBox::warning(this, "Kill Process",
                             QString("Permission denied: you do not own %1 (PID %2).")
                                 .arg(name).arg(pid));
    } else if (errno == ESRCH) {
        QMessageBox::information(this, "Kill Process",
                                 "That process has already exited.");
    } else {
        QMessageBox::warning(this, "Kill Process",
                             QString("Could not signal the process: %1")
                                 .arg(QString::fromLocal8Bit(std::strerror(errno))));
    }
}
