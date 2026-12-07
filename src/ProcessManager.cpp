#include "ProcessManager.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <system_error>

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

}

std::vector<ProcessInfo> ProcessManager::listProcesses() const
{
    std::vector<ProcessInfo> processes;
    std::error_code ec;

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
        processes.push_back(info);
    }

    std::sort(processes.begin(), processes.end(),
              [](const ProcessInfo &a, const ProcessInfo &b) { return a.pid < b.pid; });

    return processes;
}
