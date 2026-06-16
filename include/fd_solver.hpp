#pragma once 

#include "option.hpp"
#include "solver_result.hpp"

double interpolate_price(
    const double* values,
    int stock_steps,
    double stock_step_size,
    double S0
);

SolverResult solve_fd_serial(
    const Option& option,
    int stock_steps,
    int time_steps
);