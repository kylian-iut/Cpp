#include "headers/GaussianGenerator.h"
#include <cmath>
#include <stdexcept>

#define M_PI 3.14159265358979323846
#define MIN_U 1e-12

using namespace std;

GaussianGenerator::GaussianGenerator():
    TimeSeriesGenerator(), mean(0.0), standardDeviation(1.0) {}

GaussianGenerator::GaussianGenerator(double _mean, double _strandardDerivation):
    TimeSeriesGenerator(), mean(_mean), standardDeviation(_strandardDerivation) {
        if (_strandardDerivation < 0.0) throw invalid_argument("L'ecart-type doit etre positif ou nul.");
    }

GaussianGenerator::GaussianGenerator(double _mean, double _standardDeviation, int _seed):
    TimeSeriesGenerator(_seed), mean(_mean), standardDeviation(_standardDeviation) {
        if (_standardDeviation < 0.0) throw invalid_argument("L'ecart-type doit etre positif ou nul.");
    }

vector<double> GaussianGenerator::generateTimeSeries(int size){
    if (size < 0) throw invalid_argument("La taille doit etre positive ou nulle.");

    vector<double> result;
    while (static_cast<int>(result.size()) < size) {
        std::uniform_real_distribution<double> uniform(0.0, 1.0);
        double u1 = uniform(rng);
        double u2 = uniform(rng);
        if (u1 < MIN_U) u1 = MIN_U;

        const double radius = std::sqrt(-2.0 * std::log(u1));
        const double z0 = radius * std::cos(2* M_PI * u2);
        const double z1 = radius * std::sin(2* M_PI * u2);

        result.push_back(mean + standardDeviation * z0);
        if (static_cast<int>(result.size()) < size)
            result.push_back(mean + standardDeviation * z1);
    }
    return result;

}