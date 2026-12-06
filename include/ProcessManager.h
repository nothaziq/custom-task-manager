#pragma once

#include <vector>

#include "ProcessInfo.h"

class ProcessManager {
public:
    std::vector<ProcessInfo> listProcesses() const;
};
