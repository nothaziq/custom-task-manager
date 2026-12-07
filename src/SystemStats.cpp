#include "SystemStats.h"

#include <fstream>
#include <sstream>
#include <string>

namespace {

long readMeminfoValue(const std::string &key)
{
    std::ifstream file("/proc/meminfo");
    std::string line;
    while (std::getline(file, line)) {
        if (line.rfind(key, 0) == 0) {
            std::istringstream stream(line.substr(key.size()));
            long kb = 0;
            stream >> kb;
            return kb;
        }
    }
    return 0;
}

}

SystemSnapshot SystemStats::read()
{
    SystemSnapshot snapshot;

    std::ifstream file("/proc/stat");
    std::string label;
    file >> label;

    unsigned long long total = 0;
    unsigned long long idle = 0;
    for (int i = 0; i < 8; ++i) {
        unsigned long long value = 0;
        file >> value;
        total += value;
        if (i == 3 || i == 4) {
            idle += value;
        }
    }

    if (hasPrevious && total > previousTotal) {
        const double totalDelta = static_cast<double>(total - previousTotal);
        const double idleDelta = static_cast<double>(idle - previousIdle);
        snapshot.cpuPercent = 100.0 * (totalDelta - idleDelta) / totalDelta;
    }
    previousTotal = total;
    previousIdle = idle;
    hasPrevious = true;

    snapshot.memTotalKb = readMeminfoValue("MemTotal:");
    snapshot.memUsedKb = snapshot.memTotalKb - readMeminfoValue("MemAvailable:");
    return snapshot;
}
