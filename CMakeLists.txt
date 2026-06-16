cmake_minimum_required(VERSION 3.20)

project(GridForge VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(gridforge_core
    src/black_scholes.cpp
    src/fd_solver_serial.cpp
)

target_include_directories(gridforge_core PUBLIC include)

add_executable(gridforge
    src/main.cpp
)

target_link_libraries(gridforge PRIVATE gridforge_core)

add_executable(test_black_scholes
    tests/test_black_scholes.cpp
)

target_link_libraries(test_black_scholes PRIVATE gridforge_core)

add_executable(test_fd_solver
    tests/test_fd_solver.cpp
)

target_link_libraries(test_fd_solver PRIVATE gridforge_core)

enable_testing()

add_test(
    NAME black_scholes_tests
    COMMAND test_black_scholes
)

add_test(
    NAME finite_difference_tests
    COMMAND test_fd_solver
)