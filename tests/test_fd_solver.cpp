#include "fd_solver.hpp"
#include "option.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

using std::abs;
using std::cerr;
using std::cout;
using std::runtime_error;

void require_near(
    double actual,
    double expected,
    double tolerance,
    const char* test_name
) {
    const double error = abs(actual - expected);

    if (error > tolerance) {
        cerr << "Test failed: " << test_name << "\n";
        cerr << "  Expected:  " << expected << "\n";
        cerr << "  Actual:    " << actual << "\n";
        cerr << "  Error:     " << error << "\n";
        cerr << "  Tolerance: " << tolerance << "\n";
        throw runtime_error("Test failed.");
    }

    cout << "Passed: " << test_name << "\n";
}

void test_fd_call_price_close_to_analytical() {
    Option option {
        100.0,
        100.0,
        1.0,
        0.05,
        0.20,
        OptionType::Call
    };

    const SolverResult result = solve_fd_serial(option, 400, 10000);

    require_near(
        result.numerical_price,
        result.analytical_price,
        0.10,
        "FD call price close to analytical"
    );
}

void test_fd_put_price_close_to_analytical() {
    Option option {
        100.0,
        100.0,
        1.0,
        0.05,
        0.20,
        OptionType::Put
    };

    const SolverResult result = solve_fd_serial(option, 400, 10000);

    require_near(
        result.numerical_price,
        result.analytical_price,
        0.10,
        "FD put price close to analytical"
    );
}

int main() {
    try {
        test_fd_call_price_close_to_analytical();
        test_fd_put_price_close_to_analytical();
    } catch (const std::exception& error) {
        cerr << error.what() << "\n";
        return 1;
    }

    cout << "All finite-difference solver tests passed.\n";
    return 0;
}