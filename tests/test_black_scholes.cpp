#include "black_scholes.hpp"
#include "option.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

using std::abs;
using std::exp;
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
        cerr << "  Expected: " << expected << "\n";
        cerr << "  Actual:   " << actual << "\n";
        cerr << "  Error:    " << error << "\n";
        cerr << "  Tolerance:" << tolerance << "\n";
        throw runtime_error("Test failed.");
    }

    cout << "Passed: " << test_name << "\n";
}

void test_call_price() {
    Option option {
        100.0,
        100.0,
        1.0,
        0.05,
        0.20,
        OptionType::Call
    };

    const double price = black_scholes_price(option);

    require_near(
        price,
        10.4506,
        1e-4,
        "European call price"
    );
}

void test_put_price() {
    Option option {
        100.0,
        100.0,
        1.0,
        0.05,
        0.20,
        OptionType::Put
    };

    const double price = black_scholes_price(option);

    require_near(
        price,
        5.5735,
        1e-4,
        "European put price"
    );
}

void test_put_call_parity() {
    const double S0 = 100.0;
    const double K = 100.0;
    const double T = 1.0;
    const double r = 0.05;
    const double sigma = 0.20;

    Option call {
        S0,
        K,
        T,
        r,
        sigma,
        OptionType::Call
    };

    Option put {
        S0,
        K,
        T,
        r,
        sigma,
        OptionType::Put
    };

    const double call_price = black_scholes_price(call);
    const double put_price = black_scholes_price(put);

    const double left = call_price - put_price;
    const double right = S0 - K * exp(-r * T);

    require_near(
        left,
        right,
        1e-10,
        "Put-call parity"
    );
}

void test_invalid_inputs() {
    Option option {
        -100.0,
        100.0,
        1.0,
        0.05,
        0.20,
        OptionType::Call
    };

    bool threw = false;

    try {
        (void)black_scholes_price(option);
    } catch (const std::invalid_argument&) {
        threw = true;
    }

    if (!threw) {
        throw runtime_error("Test failed: invalid inputs should throw.");
    }

    cout << "Passed: invalid inputs throw\n";
}

int main() {
    try {
        test_call_price();
        test_put_price();
        test_put_call_parity();
        test_invalid_inputs();
    } catch (const std::exception& error) {
        cerr << error.what() << "\n";
        return 1;
    }

    cout << "All Black-Scholes tests passed.\n";
    return 0;
}