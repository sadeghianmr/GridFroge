#pragma once 

#include "option.hpp"
#include "solver_result.hpp"

SolverResult solve_fd_serial(
    const Option& option,
    int stock_steps,
    int time_steps
);