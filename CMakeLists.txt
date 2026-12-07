cmake_minimum_required(VERSION 3.16)
project(CustomTaskManager VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(custom-task-manager
    src/main.cpp
    src/MainWindow.cpp
    src/ProcessManager.cpp
    src/SystemStats.cpp
    include/MainWindow.h
)

target_include_directories(custom-task-manager PRIVATE include)
target_link_libraries(custom-task-manager PRIVATE Qt6::Widgets)
