#include "api.hpp"
#include "lookback.hpp"
#include "montecarlo.hpp"


// ------------------------------
//   Prix Lookback
// ------------------------------
DLL_EXPORT double DLL_LookbackPrice(double S0, double r, double sigma,
                                    double T, int steps, int sims)
{
    LookbackOption opt(OptionType::CALL, S0, r, sigma, T, steps, sims);
    return opt.price();
}

// ------------------------------
//   Greeks : Delta, Gamma, Vega, Rho, Theta
// ------------------------------
DLL_EXPORT void DLL_LookbackGreeks(double S0, double r, double sigma,
                                   double T, int steps, int sims,
                                   double* outGreeks)
{
    LookbackOption opt(OptionType::CALL, S0, r, sigma, T, steps, sims);

    outGreeks[0] = opt.delta();
    outGreeks[1] = opt.gamma();
    outGreeks[2] = opt.vega();
    outGreeks[3] = opt.rho();
    outGreeks[4] = opt.theta();
}

DLL_EXPORT void DLL_LookbackPaths(double S0, double r, double sigma,
                                  double T, int steps, int sims,
                                  double* outPaths)
{
    LookbackOption opt(OptionType::PUT, S0, r, sigma, T, steps, sims);
    MonteCarloSimulator mc(r, sigma, T, steps);

    for (int k = 0; k < sims; ++k)
    {
        auto path = mc.simulate_path(S0);

        for (int i = 0; i <= steps; ++i)
            outPaths[k * (steps + 1) + i] = path[i];
    }
}

DLL_EXPORT void DLL_PayoffDistribution(double S0, double r, double sigma,
                                       double T, int steps, int sims,
                                       double* output)
{
    LookbackOption opt(OptionType::CALL, S0, r, sigma, T, steps, sims);

    for (int i = 0; i < sims; ++i)
    {
        MonteCarloSimulator mc(r, sigma, T, steps);
        auto path = mc.simulate_path(S0);
        output[i] = opt.payoff(path);
    }
}
DLL_EXPORT double DLL_LookbackDelta(double S0, double r, double sigma,
                                    double T, int steps, int sims)
{
    LookbackOption opt(OptionType::CALL, S0, r, sigma, T, steps, sims);
    return opt.delta();
}
DLL_EXPORT double DLL_LookbackGamma(double S0, double r, double sigma,
                                    double T, int steps, int sims)
{
    LookbackOption opt(OptionType::CALL, S0, r, sigma, T, steps, sims);
    return opt.gamma();
}
DLL_EXPORT double DLL_LookbackVega(double S0, double r, double sigma,
                                   double T, int steps, int sims)
{
    LookbackOption opt(OptionType::CALL, S0, r, sigma, T, steps, sims);
    return opt.vega();
}
DLL_EXPORT double DLL_LookbackRho(double S0, double r, double sigma,
                                  double T, int steps, int sims)
{
    LookbackOption opt(OptionType::CALL, S0, r, sigma, T, steps, sims);
    return opt.rho();
}
DLL_EXPORT double DLL_LookbackTheta(double S0, double r, double sigma,
                                    double T, int steps, int sims)
{
    LookbackOption opt(OptionType::CALL, S0, r, sigma, T, steps, sims);
    return opt.theta();
}

 

