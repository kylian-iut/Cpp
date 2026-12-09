#include "headers/StepGenerator.h"
#include <stdexcept>

StepGenerator::StepGenerator() : TimeSeriesGenerator() {}
StepGenerator::StepGenerator(int seedValue) : TimeSeriesGenerator(seedValue) {}

vector<double> StepGenerator::generateTimeSeries(int size){
    if (size < 0) throw invalid_argument("La taille doit etre positive ou nulle.");

    vector<double> result;
    if (size == 0) return result;

    result.reserve(static_cast<std::size_t>(size));
    result.push_back(0.0);

    bernoulli_distribution chooseNewValue(0.5);
    uniform_int_distribution<int> randomValue(0, 100);

    for (int i = 1; i < size; ++i) {
        if (chooseNewValue(rng))
            result.push_back(static_cast<double>(randomValue(rng)));
        else
            result.push_back(result.back());
    }
    return result;
}