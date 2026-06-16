#include "option.hpp"
#include "fd_solver.hpp"

#include <iomanip>
#include <iostream>

using std::cout;
using std::fixed;
using std::setprecision;
using std::endl;

int main() {
    Option option {
        100.0, // S0
        100.0, // K
        1.0,   // T
        0.05,  // r
        0.2,   // sigma
        OptionType::Call // type
    };

    const int stock_steps = 400;
    const int time_steps = 10000;

    const SolverResult result = solve_fd_serial(
        option, 
        stock_steps, 
        time_steps
    );

    cout << fixed << setprecision(6);
    
    cout << "GrideFroge" << endl;
    cout << "-------------------------------" << endl;
    cout << "Option Type: " << option_type_to_string(option.type) << endl;
    cout << "Initial Stock Price (S0): " << option.S0 << endl;
    cout << "Strike Price (K): " << option.K << endl;
    cout << "Time to Maturity (T): " << option.T << " years" << endl;
    cout << "Risk-Free Rate (r): " << option.r * 100 << " %" << endl;
    cout << "Volatility (sigma): " << option.sigma * 100 << " %" << endl;
    cout << "Stock Steps: " << stock_steps << endl;
    cout << "Time Steps: " << time_steps << endl;
    cout << endl;
    cout << "Analytical Price: " << result.analytical_price << endl;
    cout << "Numerical Price: " << result.numerical_price << endl;
    cout << "Absolute Error: " << result.absolute_error << endl;
    cout << "Runtime: " << result.runtime_seconds << " seconds" << endl;

    return 0;
}