# Project Notes

Custom Task Manager for CS 225/L Operating Systems (Air University Islamabad).
Platform: Fedora Linux, C++17, Qt 6 Widgets, CMake + Ninja.

## Architecture

| File | Responsibility |
|---|---|
| `ProcessInfo.h` | Plain struct: pid, name, memoryKb, state, stateText, cpuPercent |
| `ProcessManager` | Reads `/proc` and builds the process list. Remembers the previous CPU readings |
| `SystemStats` | Reads total CPU and RAM for the summary bar |
| `MainWindow` | The Qt window: table, search box, summary bar, kill button, refresh timer |
| `main.cpp` | Starts Qt, applies the dark stylesheet, shows the window |

Data flow: `QTimer` fires every 1.5 s -> `MainWindow::refresh()` -> `ProcessManager::listProcesses()` reads `/proc` -> the table is rebuilt -> `SystemStats` updates the summary bar.

The GUI never parses `/proc` itself. All OS-facing code is in `ProcessManager` and `SystemStats`.

## How each value is obtained

| Value | Source | Notes |
|---|---|---|
| Process list | numeric directories in `/proc` | Each directory name is a PID |
| Name | `/proc/[pid]/comm` | Truncated to 15 characters by the kernel |
| Memory | `VmRSS` in `/proc/[pid]/status` | Resident set size, in kB. Kernel threads have none, so we show 0 |
| State | field after the last `)` in `/proc/[pid]/stat` | R, S, D, T, Z, I mapped to text |
| Process CPU % | `utime + stime` in `/proc/[pid]/stat` | Fields 14 and 15, in clock ticks |
| System CPU % | first line of `/proc/stat` | Total ticks across all cores |
| System RAM | `MemTotal` and `MemAvailable` in `/proc/meminfo` | Used = total - available |

## CPU formulas

Process: `CPU % = 100 x (process ticks now - before) x cores / (total ticks now - before)`

System: `CPU % = 100 x (total delta - idle delta) / total delta`, where idle = idle + iowait.

A single reading is a running total since boot, so a percentage always needs two readings. The first reading is stored and the second one produces the first valid percentage.

## Design decisions

- **/proc over system calls for reading.** It is the interface the kernel provides for process information, and tools like `top` use it.
- **Parse `stat` from the last `)`.** The name sits in brackets and can contain spaces or `)`, so splitting on spaces would break.
- **QTimer, not a thread.** Reading `/proc` takes a few milliseconds, so a timer on the main thread keeps the code simple and avoids locks and data races.
- **SIGTERM, not SIGKILL.** SIGTERM lets the process clean up. The kernel enforces permissions, so we report `EPERM` instead of checking ownership ourselves.
- **Qt Fusion style plus a stylesheet.** Looks identical on every teammate's laptop.

## Edge cases handled

- A process exits while we read it: the file fails to open and we skip it or use a default.
- Unreadable files (permissions): same handling, no crash.
- PID reuse: a CPU reading lower than the previous one is ignored for that interval.
- New process: shows 0.0% for its first interval.
- Kill on a vanished process: `ESRCH` is reported to the user.
- PID 1 and the app itself cannot be killed from the GUI.
- The table keeps scroll position and the selected PID across refreshes.

## Known limitations

- CPU % can slightly exceed 100 because the two files are read at slightly different instants.
- Names are truncated to 15 characters (`comm` limit).
- RSS counts shared memory in each process, so process memory values do not add up to total RAM.
- Linux only. It depends on `/proc`.
- No per-thread view. Threads live under `/proc/[pid]/task/`.

## Viva questions to practice

1. What is `/proc` and why is it called a virtual filesystem?
2. What does each process state (R, S, D, T, Z, I) mean?
3. Why can't CPU usage be computed from one reading?
4. Why do we multiply by the number of cores?
5. What is the difference between RSS and virtual memory?
6. What does `kill()` actually do? What is the difference between SIGTERM and SIGKILL?
7. Why does the kill of a root process fail for a normal user?
8. Why did you choose a timer instead of a thread?
9. Does your program implement a scheduling algorithm? (No. It observes the Linux scheduler.)
10. What is a zombie process?
11. Why does your app show itself as Running in its own list?
12. What happens if a process exits between listing it and reading its files?

## Test log

| Date | Test | Result |
|---|---|---|
| 7 Dec | Process count vs `ls /proc` | Within about 10 (live system) |
| 7 Dec | Memory vs `ps` | Matched for stable processes |
| 7 Dec | State vs `ps` | First letter matched |
| 7 Dec | CPU with `yes` | About 100% |
| 7 Dec | Summary bar vs `free` and `top` | RAM matched, CPU close |
| 7 Dec | Kill: normal, root-owned, self | Worked, denied, protected |

## Team and viva ownership

| Member | Roll no. | Feature to explain end to end |
|---|---|---|
| Hareem Shakeel | 242204 | Kill and signals, report |
| Muhammad Haziq Shahid | 242242 | Process discovery, CPU monitoring |
| Muhammad Shozab | 242252 | Table, sort, search, UI |
| Muhammad Zain | 242254 | Memory, state, summary bar |

Everyone must still be able to answer questions on every part.
