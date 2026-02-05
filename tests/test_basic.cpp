#include <iostream>
#include <iomanip>
#include "lookback.hpp"
#include "greeks.hpp"
#include"montecarlo.hpp"
#include"blackscholes.hpp"

int main()
{
    std::cout << "=== Lookback Option Monte-Carlo CALL Test ===\n";

    // ----- Paramètres du test -----
    double S0     = 30;   // Prix initial de l'actif sous-jacent
    double r      = 0.08;
    double sigma  = 0.30;
    double T      = 1.0;
    int steps     = 250;      // 1 année = 252 jours boursiers
    int sims      = 10000;    // nombre de simulations Monte Carlo

    // ----- Création d'une option Lookback Call -----
    LookbackOption opt_call(
        OptionType::CALL,
        S0, r, sigma,
        T,
        steps,
        sims
    );

    // ----- Calcul du prix -----
    double price_call = opt_call.price();
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Price : " << price_call << "\n";

    // ----- Calcul des Greeks -----
    std::cout << "\n=== Greeks(CALL ) ===\n";

    double delta_call = Greeks::delta(opt_call, 0.5);
    double gamma_call = Greeks::gamma(opt_call, 0.5);
    double vega_call  = Greeks::vega(opt_call, 0.5);
    double rho_call   = Greeks::rho(opt_call, 0.5);
    double theta_call = Greeks::theta(opt_call, 0.5);
    std::cout << "Delta : " << delta_call << "\n";
    std::cout << "Gamma : " << gamma_call << "\n";
    std::cout << "Vega  : " << vega_call  << "\n";
    std::cout << "Rho   : " << rho_call   << "\n";
    std::cout << "Theta : " << theta_call << "\n";

    std::cout << "\n=== Test Completed Successfully (CALL) ===\n";
    
    std::cout << "=== Lookback Option Monte-Carlo PUT Test ===\n";

    // ----- Création d'une option Lookback Call -----
    LookbackOption opt_put(
        OptionType::PUT,
        S0, r, sigma,
        T,
        steps,
        sims
    );

    // ----- Calcul du prix -----
    double price_put = opt_put.price();
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Price : " << price_put << "\n";

    // ----- Calcul des Greeks -----
    std::cout << "\n=== Greeks ===\n";

    double delta_put = Greeks::delta(opt_put, 0.5);
    double gamma_put = Greeks::gamma(opt_put, 0.5);
    double vega_put  = Greeks::vega(opt_put, 0.5);
    double rho_put   = Greeks::rho(opt_put, 0.5);
    double theta_put = Greeks::theta(opt_put  , 0.5);
    std::cout << "Delta : " << delta_put << "\n";
    std::cout << "Gamma : " << gamma_put << "\n";
    std::cout << "Vega  : " << vega_put  << "\n";
    std::cout << "Rho   : " << rho_put   << "\n";
    std::cout << "Theta : " << theta_put << "\n";

    std::cout << "\n=== Test Completed Successfully(PUT ) ===\n";
    return 0;
}
