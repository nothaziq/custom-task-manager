# Custom Task Manager

A graphical Linux process monitor built for **CS 225/L Operating Systems**
(Air University Islamabad, BSSE Fall 2024 B). It reads real process data from
the `/proc` virtual filesystem and shows it in a Qt 6 window.

![Custom Task Manager](docs/screenshot.png)

## Features

- Live list of all running processes (PID, name, CPU %, memory, state)
- Automatic refresh every 1.5 seconds
- System summary bar: total CPU usage, RAM usage, process count
- Click any column header to sort (numeric columns sort by value)
- Search by process name or PID
- Terminate a process with SIGTERM, with confirmation and permission handling

## How it works

| Information | Source | OS concept |
|---|---|---|
| Process list | directories in `/proc` | Processes and PIDs |
| Name | `/proc/[pid]/comm` | Process identity |
| Memory | `VmRSS` in `/proc/[pid]/status` | Resident memory (RAM) |
| State | 3rd field of `/proc/[pid]/stat` | Process states |
| Process CPU % | `utime + stime` in `/proc/[pid]/stat` | CPU time accounting |
| System CPU % | first line of `/proc/stat` | CPU utilization |
| System RAM | `/proc/meminfo` | Memory management |
| Kill | `kill(pid, SIGTERM)` | System calls and signals |

CPU usage is calculated from the difference between two readings:

    process CPU % = 100 x (process ticks now - before) x cores / (total ticks now - before)
    system CPU %  = 100 x (total delta - idle delta) / total delta

This tool observes the Linux scheduler and memory manager. It does not
implement its own scheduling algorithm.

## Requirements (Fedora)

```bash
sudo dnf install gcc-c++ cmake ninja-build git qt6-qtbase-devel qt6-qtwayland
```

## Build

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

## Run

```bash
./build/custom-task-manager
```

Do not run it with `sudo`. As a normal user, the kernel only lets you signal
your own processes, which keeps the Kill button safe.

## Project structure

```
include/   ProcessInfo.h, ProcessManager.h, SystemStats.h, MainWindow.h
src/       main.cpp, ProcessManager.cpp, SystemStats.cpp, MainWindow.cpp
docs/      project notes and screenshots
```

## Team

- Hareem Shakeel (242204)
- Muhammad Haziq Shahid (242242)
- Muhammad Shozab (242252)
- Muhammad Zain (242254)
