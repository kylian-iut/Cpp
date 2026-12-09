#include "headers/TimeSeriesGenerator.h"
#include <vector>
#include <iostream>
#include <ctime>

using namespace std;

TimeSeriesGenerator::TimeSeriesGenerator(): 
    seed(static_cast<int>(random_device{}())), 
    rng(static_cast<unsigned int>(seed)) {}

TimeSeriesGenerator::TimeSeriesGenerator(int _seed):
    seed(_seed), rng(static_cast<unsigned int>(_seed)) {}

void TimeSeriesGenerator::printTimeSeries(const vector<double>& series) {
    for (size_t i = 0; i < series.size(); ++i) {
        cout << series[i];
        if (i + 1 < series.size()) cout << ' ';
    }
    cout << '\n';
}
