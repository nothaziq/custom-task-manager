#pragma once

#include <string>

struct ProcessInfo {
    int pid = 0;
    std::string name;
    long memoryKb = 0;
    char state = '?';
    std::string stateText = "Unknown";
    double cpuPercent = 0.0;
};
