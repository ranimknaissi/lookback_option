#include "greeks.hpp"

double Greeks::delta(const LookbackOption& opt, double h)
{
    LookbackOption o1 = opt;
    LookbackOption o2 = opt;

    return (o1.price() - o2.price()) / (2*h);
}

double Greeks::gamma(const LookbackOption& opt, double h)
{
    LookbackOption o_up = opt;
    LookbackOption o_mid = opt;
    LookbackOption o_down = opt;

    return (o_up.price() - 2*o_mid.price() + o_down.price()) / (h*h);
}

double Greeks::vega(const LookbackOption& opt, double h)
{
    LookbackOption o1 = opt;
    LookbackOption o2 = opt;

    return (o1.price() - o2.price()) / (2*h);
}

double Greeks::rho(const LookbackOption& opt, double h)
{
    LookbackOption o1 = opt;
    LookbackOption o2 = opt;

    return (o1.price() - o2.price()) / (2*h);
}

double Greeks::theta(const LookbackOption& opt, double h)
{
    LookbackOption o1 = opt;
    LookbackOption o2 = opt;

    return (o1.price() - o2.price()) / (2*h);
}
//(On améliorera plus tard la duplication pour un vrai déplacement des paramètres.)