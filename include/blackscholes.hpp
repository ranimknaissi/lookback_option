#ifndef BLACKSCHOLES_HPP
#define BLACKSCHOLES_HPP

#include <random>
#include <cmath>

class BlackScholesProcess {
private:
    double r_;        // taux sans risque
    double sigma_;    // volatilité
    std::mt19937 gen_;
    std::normal_distribution<> N_;

public:
    BlackScholesProcess(double r, double sigma);

    double evolve(double S, double dt);
};

#endif
