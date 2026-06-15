# GridForge Math Notes

## Goal

GridForge numerically prices European call and put options using the Black-Scholes PDE and a finite-difference method. The numerical result is validated against the analytical Black-Scholes formula.

## Model Inputs

The solver uses the following inputs:

- `S0`: current stock price
- `K`: strike price
- `T`: time to maturity in years
- `r`: risk-free interest rate
- `sigma`: volatility
- `type`: call or put

## Black-Scholes PDE

The Black-Scholes PDE is:

```math
\frac{\partial V}{\partial t}
+ \frac{1}{2}\sigma^2 S^2 \frac{\partial^2 V}{\partial S^2}
+ rS\frac{\partial V}{\partial S}
- rV = 0
````

where `V` is the option value, `S` is the stock price, `t` is time, `sigma` is volatility, and `r` is the risk-free rate.

## Analytical Black-Scholes Formula

The analytical formula is used as a reference solution for European options.

```math
d_1 = \frac{\ln(S_0/K) + (r + \frac{1}{2}\sigma^2)T}{\sigma\sqrt{T}}
```

```math
d_2 = d_1 - \sigma\sqrt{T}
```

European call:

```math
C = S_0N(d_1) - Ke^{-rT}N(d_2)
```

European put:

```math
P = Ke^{-rT}N(-d_2) - S_0N(-d_1)
```

## Payoff at Expiration

Call option:

```math
V(S,T) = \max(S-K,0)
```

Put option:

```math
V(S,T) = \max(K-S,0)
```

## Grid Setup

The stock-price grid is:

```math
S_i = i\Delta S
```

where:

```math
\Delta S = \frac{S_{max}}{M}
```

The time step is:

```math
\Delta t = \frac{T}{N}
```

Initial MVP values:

```text
Smax = 4K
M = 400
N = 10000
```

## Explicit Finite-Difference Scheme

The update rule is:

```math
V_i^n = a_iV_{i-1}^{n+1} + b_iV_i^{n+1} + c_iV_{i+1}^{n+1}
```

where:

```math
a_i = \frac{1}{2}\Delta t(\sigma^2 i^2 - ri)
```

```math
b_i = 1 - \Delta t(\sigma^2 i^2 + r)
```

```math
c_i = \frac{1}{2}\Delta t(\sigma^2 i^2 + ri)
```

## Boundary Conditions

For a call option:

```text
V(0,t) = 0
V(Smax,t) = Smax - K * exp(-r * remaining_time)
```

For a put option:

```text
V(0,t) = K * exp(-r * remaining_time)
V(Smax,t) = 0
```

## Validation Strategy

The solver will be validated in two ways:

1. Compare the finite-difference price against the analytical Black-Scholes formula.
2. Run convergence tests by increasing the grid resolution and checking whether the error decreases.

Example validation target:

```text
S0 = 100
K = 100
T = 1.0
r = 0.05
sigma = 0.20

Expected call price: approximately 10.4506
Expected put price: approximately 5.5735
```

