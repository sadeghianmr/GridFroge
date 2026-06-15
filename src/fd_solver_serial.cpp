#include "fd_solver.hpp"
#include "black_scholes.hpp"

using std::abs;

SolverResult solve_fd_serial(
    const Option& option,
    int stock_steps,
    int time_steps
) {
    (void)stock_steps;
    (void)time_steps;

    const double analytical_price = black_scholes_price(option);

    const double numerical_price = analytical_price; // Placeholder for the actual numerical price from the finite difference method

    return SolverResult {
        numerical_price,
        analytical_price, 
        abs(analytical_price - numerical_price), 
        0.0
    };
}