#include <QApplication>
#include <QMainWindow>

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <thread>

#include "ProcessManager.h"

int main(int argc, char *argv[])
{
    ProcessManager manager;
    manager.listProcesses();
    std::this_thread::sleep_for(std::chrono::seconds(2));
    auto processes = manager.listProcesses();

    std::sort(processes.begin(), processes.end(),
              [](const ProcessInfo &a, const ProcessInfo &b) { return a.cpuPercent > b.cpuPercent; });

    std::cout << "Found " << processes.size() << " processes. Top 10 by CPU:" << std::endl;
    std::cout << std::fixed << std::setprecision(1);
    for (std::size_t i = 0; i < processes.size() && i < 10; ++i) {
        std::cout << processes[i].pid << "  "
                  << processes[i].name << "  "
                  << processes[i].cpuPercent << "%  "
                  << processes[i].memoryKb << " kB  "
                  << processes[i].stateText << std::endl;
    }

    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Custom Task Manager");
    window.resize(900, 600);
    window.show();

    return app.exec();
}
