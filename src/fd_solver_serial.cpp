#include "fd_solver.hpp"
#include "black_scholes.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <stdexcept>
#include <vector>

using std::chrono::duration;
using std::chrono::high_resolution_clock;
using std::exp;
using std::floor;
using std::invalid_argument;
using std::max;
using std::min;
using std::vector;

double interpolate_price(
    const double* values,
    int stock_steps,
    double stock_step_size,
    double S0
) {
    if (S0 <= 0.0) {
        return values[0];
    }

    const double raw_index = S0 / stock_step_size;
    const int lower_index = static_cast<int>(floor(raw_index));

    if (lower_index >= stock_steps) {
        return values[stock_steps];
    }

    const int upper_index = lower_index + 1;
    const double weight = raw_index - lower_index;

    return (1.0 - weight) * values[lower_index]
         + weight * values[upper_index];
}

SolverResult solve_fd_serial(
    const Option& option,
    int stock_steps,
    int time_steps
) {
    if (stock_steps < 3) {
        throw invalid_argument("stock_steps must be at least 3.");
    }

    if (time_steps < 1) {
        throw invalid_argument("time_steps must be at least 1.");
    }

    if (
        option.S0 <= 0.0 ||
        option.K <= 0.0 ||
        option.T <= 0.0 ||
        option.sigma <= 0.0
    ) {
        throw invalid_argument("Invalid option input.");
    }

    const auto start_time = high_resolution_clock::now();

    const double analytical = black_scholes_price(option);

    const double Smax = 4.0 * option.K;
    const double dS = Smax / static_cast<double>(stock_steps);
    const double dt = option.T / static_cast<double>(time_steps);

    vector<double> old_values(stock_steps + 1, 0.0);
    vector<double> new_values(stock_steps + 1, 0.0);

    // Terminal payoff at maturity.
    for (int i = 0; i <= stock_steps; ++i) {
        const double S = static_cast<double>(i) * dS;

        if (option.type == OptionType::Call) {
            old_values[i] = max(S - option.K, 0.0);
        } else {
            old_values[i] = max(option.K - S, 0.0);
        }
    }

    // Work backward in time.
    for (int n = time_steps - 1; n >= 0; --n) {
        const double t = static_cast<double>(n) * dt;
        const double remaining_time = option.T - t;

        // Boundary conditions.
        if (option.type == OptionType::Call) {
            new_values[0] = 0.0;
            new_values[stock_steps] =
                Smax - option.K * exp(-option.r * remaining_time);
        } else {
            new_values[0] =
                option.K * exp(-option.r * remaining_time);
            new_values[stock_steps] = 0.0;
        }

        // Interior finite-difference update.
        for (int i = 1; i < stock_steps; ++i) {
            const double i_double = static_cast<double>(i);

            const double sigma2_i2 =
                option.sigma * option.sigma * i_double * i_double;

            const double a =
                0.5 * dt * (sigma2_i2 - option.r * i_double);

            const double b =
                1.0 - dt * (sigma2_i2 + option.r);

            const double c =
                0.5 * dt * (sigma2_i2 + option.r * i_double);

            new_values[i] =
                a * old_values[i - 1]
              + b * old_values[i]
              + c * old_values[i + 1];
        }

        old_values.swap(new_values);
    }

    const double numerical = interpolate_price(
        old_values.data(),
        stock_steps,
        dS,
        option.S0
    );

    const auto end_time = high_resolution_clock::now();

    const duration<double> elapsed = end_time - start_time;

    SolverResult result;
    result.numerical_price = numerical;
    result.analytical_price = analytical;
    result.absolute_error = std::abs(numerical - analytical);
    result.runtime_seconds = elapsed.count();

    return result;
}