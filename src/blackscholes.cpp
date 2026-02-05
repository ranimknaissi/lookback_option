#include "blackscholes.hpp"

BlackScholesProcess::BlackScholesProcess(double r, double sigma)
    : r_(r), sigma_(sigma), N_(0.0, 1.0)
{
    std::random_device rd;
    gen_.seed(rd());
}

double BlackScholesProcess::evolve(double S, double dt)
{
    double Z = N_(gen_);
    double drift     = (r_ - 0.5 * sigma_ * sigma_) * dt;
    double diffusion = sigma_ * std::sqrt(dt) * Z;

    return S * std::exp(drift + diffusion);
}
