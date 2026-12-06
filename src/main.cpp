#include <QApplication>
#include <QMainWindow>

#include <iostream>

#include "ProcessManager.h"

int main(int argc, char *argv[])
{
    ProcessManager manager;
    const auto processes = manager.listProcesses();

    std::cout << "Found " << processes.size() << " processes" << std::endl;
    for (std::size_t i = 0; i < processes.size() && i < 15; ++i) {
        std::cout << processes[i].pid << "  " << processes[i].name << std::endl;
    }

    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Custom Task Manager");
    window.resize(900, 600);
    window.show();

    return app.exec();
}
