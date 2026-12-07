#include <QApplication>
#include <QMainWindow>

#include <iostream>

#include "ProcessManager.h"

int main(int argc, char *argv[])
{
    ProcessManager manager;
    const auto processes = manager.listProcesses();

    std::cout << "Found " << processes.size() << " processes" << std::endl;
    const std::size_t start = processes.size() > 10 ? processes.size() - 10 : 0;
    for (std::size_t i = start; i < processes.size(); ++i) {
        std::cout << processes[i].pid << "  "
                  << processes[i].name << "  "
                  << processes[i].memoryKb << " kB  "
                  << processes[i].state << "  "
                  << processes[i].stateText << std::endl;
    }

    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Custom Task Manager");
    window.resize(900, 600);
    window.show();

    return app.exec();
}
