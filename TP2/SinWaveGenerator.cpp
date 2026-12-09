#include "headers/SinWaveGenerator.h"
#include <cmath>
#include <stdexcept>

SinWaveGenerator::SinWaveGenerator():
    TimeSeriesGenerator(), amplitude(1.0), frequency(1.0), phase(0.0) {}

SinWaveGenerator::SinWaveGenerator(double a, double w, double p):
    TimeSeriesGenerator(), amplitude(a), frequency(w), phase(p) {}

SinWaveGenerator::SinWaveGenerator(double a, double w, double p, int seedValue)
    : TimeSeriesGenerator(seedValue), amplitude(a), frequency(w), phase(p) {}

vector<double> SinWaveGenerator::generateTimeSeries(int size){
    if (size < 0) throw invalid_argument("La taille doit etre positive ou nulle.");

    vector<double> result;
    result.reserve(static_cast<size_t>(size));

    for (int i=0; i<size; i++)
    {
        result.push_back(amplitude * std::sin(frequency * i + phase));
    }
    return result;
}