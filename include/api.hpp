#ifndef API_HPP
#define API_HPP

#ifdef _WIN32
#define DLL_EXPORT extern "C" __declspec(dllexport)
#else
#define DLL_EXPORT extern "C"
#endif


// === EXPORT PRINCIPAL : Prix Lookback ===
DLL_EXPORT double DLL_LookbackPrice(double S0, double r, double sigma,
                                    double T, int steps, int sims);

// === EXPORT DES GREEKS : tableau de taille 5 ===
// outGreeks[0] = Delta
// outGreeks[1] = Gamma
// outGreeks[2] = Vega
// outGreeks[3] = Rho
// outGreeks[4] = Theta
DLL_EXPORT void DLL_LookbackGreeks(double S0, double r, double sigma,
                                   double T, int steps, int sims,
                                   double* outGreeks);


DLL_EXPORT void DLL_LookbackPaths(double S0, double r, double sigma,
                                  double T, int steps, int sims,
                                  double* outPaths);

DLL_EXPORT void DLL_PayoffDistribution(double S0, double r, double sigma,
                                       double T, int steps, int sims,
                                       double* output);
 
DLL_EXPORT double DLL_LookbackDelta(double S0, double r, double sigma,
                                    double T, int steps, int sims);
DLL_EXPORT double DLL_LookbackGamma(double S0, double r, double sigma,
                                    double T, int steps, int sims);

DLL_EXPORT double DLL_LookbackVega(double S0, double r, double sigma,
                                   double T, int steps, int sims);


DLL_EXPORT double DLL_LookbackRho(double S0, double r, double sigma,
                                  double T, int steps, int sims);
DLL_EXPORT double DLL_LookbackTheta(double S0, double r, double sigma,
                                    double T, int steps, int sims);

                                    

#endif
