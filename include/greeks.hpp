#ifndef GREEKS_HPP
#define GREEKS_HPP

#include "lookback.hpp"

class Greeks {
public:
    static double delta(const LookbackOption& opt, double h = 0.01);
    static double gamma(const LookbackOption& opt, double h = 0.01);
    static double vega(const LookbackOption& opt, double h = 0.01);
    static double rho(const LookbackOption& opt, double h = 0.01);
    static double theta(const LookbackOption& opt, double h = 0.01);
};

#endif
