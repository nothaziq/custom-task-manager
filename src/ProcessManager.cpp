#include "ProcessManager.h"

#include <unistd.h>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <system_error>
#include <utility>

namespace fs = std::filesystem;

namespace {

bool isNumber(const std::string &text)
{
    return !text.empty() &&
           std::all_of(text.begin(), text.end(),
                       [](unsigned char c) { return std::isdigit(c); });
}

bool readName(int pid, std::string &name)
{
    std::ifstream file("/proc/" + std::to_string(pid) + "/comm");
    if (!file) {
        return false;
    }
    std::getline(file, name);
    return !name.empty();
}

long readMemoryKb(int pid)
{
    std::ifstream file("/proc/" + std::to_string(pid) + "/status");
    if (!file) {
        return 0;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.rfind("VmRSS:", 0) == 0) {
            std::istringstream stream(line.substr(6));
            long kb = 0;
            stream >> kb;
            return kb;
        }
    }
    return 0;
}

char readState(int pid)
{
    std::ifstream file("/proc/" + std::to_string(pid) + "/stat");
    if (!file) {
        return '?';
    }

    std::string line;
    std::getline(file, line);

    const std::size_t closeParen = line.rfind(')');
    if (closeParen == std::string::npos || closeParen + 2 >= line.size()) {
        return '?';
    }
    return line[closeParen + 2];
}

std::string stateToText(char state)
{
    switch (state) {
    case 'R': return "Running";
    case 'S': return "Sleeping";
    case 'D': return "Waiting (disk)";
    case 'T': return "Stopped";
    case 't': return "Tracing stop";
    case 'Z': return "Zombie";
    case 'X': return "Dead";
    case 'I': return "Idle";
    default:  return "Unknown";
    }
}

bool readProcessTicks(int pid, unsigned long long &ticks)
{
    std::ifstream file("/proc/" + std::to_string(pid) + "/stat");
    if (!file) {
        return false;
    }

    std::string line;
    std::getline(file, line);

    const std::size_t closeParen = line.rfind(')');
    if (closeParen == std::string::npos || closeParen + 2 >= line.size()) {
        return false;
    }

    std::istringstream stream(line.substr(closeParen + 2));
    std::string skipped;
    for (int i = 0; i < 11; ++i) {
        stream >> skipped;
    }

    unsigned long long utime = 0;
    unsigned long long stime = 0;
    stream >> utime >> stime;
    if (!stream) {
        return false;
    }

    ticks = utime + stime;
    return true;
}

unsigned long long readTotalCpuTicks()
{
    std::ifstream file("/proc/stat");
    if (!file) {
        return 0;
    }

    std::string label;
    file >> label;

    unsigned long long total = 0;
    for (int i = 0; i < 8; ++i) {
        unsigned long long value = 0;
        file >> value;
        total += value;
    }
    return total;
}

}

std::vector<ProcessInfo> ProcessManager::listProcesses()
{
    std::vector<ProcessInfo> processes;
    std::unordered_map<int, unsigned long long> currentTicks;
    std::error_code ec;

    const unsigned long long total = readTotalCpuTicks();
    const unsigned long long totalDelta = total - previousTotal;
    const long cores = sysconf(_SC_NPROCESSORS_ONLN);

    for (fs::directory_iterator it("/proc", ec), end; !ec && it != end; it.increment(ec)) {
        const std::string entry = it->path().filename().string();
        if (!isNumber(entry)) {
            continue;
        }

        ProcessInfo info;
        info.pid = std::stoi(entry);
        if (!readName(info.pid, info.name)) {
            continue;
        }
        info.memoryKb = readMemoryKb(info.pid);
        info.state = readState(info.pid);
        info.stateText = stateToText(info.state);

        unsigned long long ticks = 0;
        if (readProcessTicks(info.pid, ticks)) {
            currentTicks[info.pid] = ticks;

            const auto previous = previousTicks.find(info.pid);
            if (hasPrevious && previous != previousTicks.end() &&
                totalDelta > 0 && ticks >= previous->second) {
                const unsigned long long processDelta = ticks - previous->second;
                info.cpuPercent = 100.0 * static_cast<double>(processDelta) *
                                  static_cast<double>(cores) /
                                  static_cast<double>(totalDelta);
            }
        }

        processes.push_back(info);
    }

    std::sort(processes.begin(), processes.end(),
              [](const ProcessInfo &a, const ProcessInfo &b) { return a.pid < b.pid; });

    previousTicks = std::move(currentTicks);
    previousTotal = total;
    hasPrevious = true;

    return processes;
}
