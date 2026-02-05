#include "montecarlo.hpp"

MonteCarloSimulator::MonteCarloSimulator(double r, double sigma, double T, int steps)
    : process_(r, sigma), T_(T), steps_(steps)
{}

std::vector<double> MonteCarloSimulator::simulate_path(double S0)
{
    std::vector<double> path(steps_+1);
    path[0] = S0;

    double dt = T_ / steps_;

    for(int i = 1; i <= steps_; ++i)
        path[i] = process_.evolve(path[i-1], dt);

    return path;
}
