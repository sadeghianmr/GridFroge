#pragma once 

#include "option.hpp"

double normal_cdf(double x);

double black_scholes_price(const Option& option);