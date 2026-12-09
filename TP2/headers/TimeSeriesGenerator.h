#ifndef TIMESERIESGENERATOR_H
#define TIMESERIESGENERATOR_H

#include <random>
#include <vector>

using namespace std;

class TimeSeriesGenerator {
    protected:
        int seed;
        mt19937 rng;

    public:
        TimeSeriesGenerator();
        explicit TimeSeriesGenerator(const int seed);
        virtual ~TimeSeriesGenerator() = default;

        virtual vector<double> generateTimeSeries(int size)=0;
        static void printTimeSeries(const vector<double>& series);

};

#endif