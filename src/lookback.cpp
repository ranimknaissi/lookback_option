#include "lookback.hpp"
#include <algorithm>
#include <numeric>
#include <cmath>

LookbackOption::LookbackOption(OptionType type, double S0, double r,
                               double sigma, double T, int steps, int simulations)
    : type_(type), S0_(S0), r_(r), sigma_(sigma),
      T_(T), steps_(steps), simulations_(simulations)
{}

double LookbackOption::payoff(const std::vector<double>& path) const
{
    double ST = path.back();
    double minS = *std::min_element(path.begin(), path.end());
    double maxS = *std::max_element(path.begin(), path.end());

    if (type_ == OptionType::CALL)
        return ST - minS;        // floating strike call
    else
        return maxS - ST;        // floating strike put
}

double LookbackOption::price() const
{
    MonteCarloSimulator mc(r_, sigma_, T_, steps_);

    double sum = 0.0;
    for (int k = 0; k < simulations_; ++k)
    {
        auto path = mc.simulate_path(S0_);
        sum += payoff(path);
    }

    return std::exp(-r_ * T_) * (sum / simulations_);
}
double LookbackOption::delta() const {
    double h = 0.01;

    LookbackOption opt_up(type_, S0_ + h, r_, sigma_, T_, steps_, simulations_);
    LookbackOption opt_down(type_, S0_ - h, r_, sigma_, T_, steps_, simulations_);

    double price_up = opt_up.price();
    double price_down = opt_down.price();

    return (price_up - price_down) / (2 * h);
}

double LookbackOption::gamma() const {
    double h = 0.01;

    LookbackOption opt_up(type_, S0_ + h, r_, sigma_, T_, steps_, simulations_);
    LookbackOption opt_mid(type_, S0_,     r_, sigma_, T_, steps_, simulations_);
    LookbackOption opt_down(type_, S0_ - h, r_, sigma_, T_, steps_, simulations_);

    double price_up = opt_up.price();
    double price_mid = opt_mid.price();
    double price_down = opt_down.price();

    return (price_up - 2 * price_mid + price_down) / (h * h);
}

double LookbackOption::vega() const {
    double h = 0.01;

    LookbackOption opt_up(type_, S0_, r_, sigma_ + h, T_, steps_, simulations_);
    LookbackOption opt_down(type_, S0_, r_, sigma_ - h, T_, steps_, simulations_);

    return (opt_up.price() - opt_down.price()) / (2 * h);
}


double LookbackOption::rho() const {
    double h = 0.01;

    LookbackOption opt_up(type_, S0_, r_ + h, sigma_, T_, steps_, simulations_);
    LookbackOption opt_down(type_, S0_, r_ - h, sigma_, T_, steps_, simulations_);

    return (opt_up.price() - opt_down.price()) / (2 * h);
}


double LookbackOption::theta() const {
    double h = 0.01;

    LookbackOption opt_up(type_, S0_, r_, sigma_, T_ + h, steps_, simulations_);
    LookbackOption opt_down(type_, S0_, r_, sigma_, T_ - h, steps_, simulations_);

    return (opt_up.price() - opt_down.price()) / (2 * h);
}




