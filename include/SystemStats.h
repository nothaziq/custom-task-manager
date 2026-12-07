#pragma once

struct SystemSnapshot {
    double cpuPercent = 0.0;
    long memTotalKb = 0;
    long memUsedKb = 0;
};

class SystemStats {
public:
    SystemSnapshot read();

private:
    unsigned long long previousTotal = 0;
    unsigned long long previousIdle = 0;
    bool hasPrevious = false;
};
