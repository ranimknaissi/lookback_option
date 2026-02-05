#ifndef MONTECARLO_HPP
#define MONTECARLO_HPP

#include <vector>
#include "blackscholes.hpp"

class MonteCarloSimulator {
private:
    BlackScholesProcess process_;
    double T_;
    int steps_;

public:
    MonteCarloSimulator(double r, double sigma, double T, int steps);

    std::vector<double> simulate_path(double S0);
};

#endif
