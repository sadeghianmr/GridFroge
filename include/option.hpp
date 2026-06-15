#pragma once

#include <string>

enum class OptionType {
    Call,
    Put
};

struct Option {
    double S0; // Initial stock price
    double K; // Strike price
    double T; // Time to maturity in years
    double r; // Risk-free interest rate
    double sigma; // Volatility
    OptionType type; // Type of option (Call or Put)
};

inline std::string option_type_to_string(OptionType type) {
    return type == OptionType::Call ? "call" : "put";
}
