#pragma once

#include <string>

struct ProcessInfo {
    int pid = 0;
    std::string name;
    long memoryKb = 0;
};
