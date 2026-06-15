#pragma once

struct SolverResult {
    double numerical_price;
    double analytical_price;
    double absolute_error;
    double runtime_seconds;
};