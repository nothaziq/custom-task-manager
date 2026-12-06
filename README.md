# Custom Task Manager

A graphical Linux process monitor built for CS 225/L Operating Systems
(Air University Islamabad). It reads real process data from `/proc`.

## Team
- Hareem Shakeel (242204)
- Muhammad Haziq Shahid (242242)
- Muhammad Shozab (242252)
- Muhammad Zain (242254)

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

## Status
Project scaffold only. Process monitoring is not implemented yet.
