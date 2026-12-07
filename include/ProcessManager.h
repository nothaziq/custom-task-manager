#pragma once

#include <unordered_map>
#include <vector>

#include "ProcessInfo.h"

class ProcessManager {
public:
    std::vector<ProcessInfo> listProcesses();

private:
    std::unordered_map<int, unsigned long long> previousTicks;
    unsigned long long previousTotal = 0;
    bool hasPrevious = false;
};
