#ifndef LOOKBACK_HPP
#define LOOKBACK_HPP

#include "montecarlo.hpp"

enum class OptionType { CALL, PUT };

class LookbackOption 
{
private:
    OptionType type_;
    double S0_, r_, sigma_, T_;
    int steps_;
    int simulations_;

public:
    LookbackOption(OptionType type, double S0, double r, double sigma,
                   double T, int steps, int simulations);

    double payoff(const std::vector<double>& path) const;
    double price() const;   // Monte Carlo pricing
      // === Greeks ===
    double delta() const;
    double gamma() const;
    double vega()  const;
    double rho()   const;
    double theta() const;
};

#endif


