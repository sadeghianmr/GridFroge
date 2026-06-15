#include "black_scholes.hpp"

#include <cmath>
#include <stdexcept>

using std::erf;
using std::exp;
using std::invalid_argument;
using std::log;
using std::sqrt;

double normal_cdf(double x) {
    return 0.5 * (1.0 + erf(x / sqrt(2.0)));
}

double black_scholes_price(const Option& option) {
    if (
        option.S0 <=0.0 ||
        option.K <= 0.0 ||
        option.T <= 0.0 ||
        option.sigma <= 0.0
    ) {
        throw std::invalid_argument("Invalid Black-Scholes input parameters. All parameters must be positive.");
    }

    const double sqrt_T = sqrt(option.T);

    const double d1 = (
        log(option.S0 / option.K) +
        (option.r + 0.5 * option.sigma * option.sigma) * option.T
    )   / (option.sigma * sqrt_T);

    const double d2 = d1 - option.sigma * sqrt_T;

    if (option.type == OptionType::Call) {
        return option.S0 * normal_cdf(d1) - 
        option.K * exp(-option.r * option.T) * normal_cdf(d2);
    } 

    return option.K * exp(-option.r * option.T) * normal_cdf(-d2) - 
        option.S0 * normal_cdf(-d1);
}