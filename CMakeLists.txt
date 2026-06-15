cmake_minimum_required(VERSION 3.20)

project(GridForge VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(gridforge
    src/main.cpp
    src/black_scholes.cpp
    src/fd_solver_serial.cpp
)

target_include_directories(gridforge PRIVATE include)