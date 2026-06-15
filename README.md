# GridForge

**GridForge** is a C++ option pricing engine built around finite-difference methods for solving the Black-Scholes partial differential equation.

The project focuses on numerical computing, performance-oriented C++ design, and scalable implementations of computational finance workloads.

## Overview

GridForge prices European call and put options by solving the Black-Scholes PDE on a discrete stock-price and time grid. The numerical result can be compared against the analytical Black-Scholes formula to verify accuracy.

The project is designed as a foundation for experimenting with different high-performance computing backends, including CPU parallelism, GPU acceleration, and distributed execution.

## Features

- European call and put option pricing
- Black-Scholes analytical pricing for validation
- Explicit finite-difference PDE solver
- Synthetic option inputs for reproducible testing
- CMake-based C++ project structure

## Technical Focus

GridForge is intended to explore:

- finite-difference numerical methods
- grid-based computation
- performance-oriented C++
- validation of numerical results
- parallel and accelerated computing backends

## Build

```bash
cmake -S . -B build
cmake --build build
./build/gridforge
```

## Example Output

```text
GridForge
---------
Option type:        call
S0:                 100.000000
K:                  100.000000
T:                  1.000000
r:                  0.050000
sigma:              0.200000

Analytical price:   10.450584
Numerical price:    10.450584
Absolute error:     0.000000
```

## Project Structure

```text
gridforge/
  include/      Header files
  src/          C++ source files
  tests/        Validation tests
  benchmarks/   Performance benchmarks
  data/         Synthetic input data
  docs/         Notes on numerical methods and performance
```