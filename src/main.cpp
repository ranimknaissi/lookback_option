#include <iostream>
#include <iomanip>
#include "lookback.hpp"
#include "greeks.hpp"
#include"montecarlo.hpp"
#include"blackscholes.hpp"

int main()
{
    std::cout << "=== Lookback Option Monte-Carlo Test ===\n";

    // ----- Paramètres du test -----
    double S0     = 30;   // Prix initial de l'actif sous-jacent
    double r      = 0.08;
    double sigma  = 0.30;
    double T      = 1.0;
    int steps     = 250;      // 1 année = 252 jours boursiers
    int sims      = 10000;    // nombre de simulations Monte Carlo

    // ----- Création d'une option Lookback Call -----
    LookbackOption opt(
        OptionType::PUT,
        S0, r, sigma,
        T,
        steps,
        sims
    );

    // ----- Calcul du prix -----
    double price = opt.price();
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Price : " << price << "\n";

    // ----- Calcul des Greeks -----
    std::cout << "\n=== Greeks ===\n";

    double delta = Greeks::delta(opt, 0.5);
    double gamma = Greeks::gamma(opt, 0.5);
    double vega  = Greeks::vega(opt, 0.5);
    double rho   = Greeks::rho(opt, 0.5);
    double theta = Greeks::theta(opt, 0.5);

    std::cout << "Delta : " << delta << "\n";
    std::cout << "Gamma : " << gamma << "\n";
    std::cout << "Vega  : " << vega  << "\n";
    std::cout << "Rho   : " << rho   << "\n";
    std::cout << "Theta : " << theta << "\n";

    std::cout << "\n=== Test Completed Successfully(PUT ) ===\n";

    return 0;
}
