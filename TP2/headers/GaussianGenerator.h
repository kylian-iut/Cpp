#ifndef GAUSSIANGENERATOR_H
#define GAUSSIANGENERATOR_H

#include "TimeSeriesGenerator.h"

class GaussianGenerator : public TimeSeriesGenerator {
    private:
        double mean;
        double standardDeviation;
    public:
        GaussianGenerator();
        GaussianGenerator(double mean, double standardDeviation);
        GaussianGenerator(double mean, double standardDeviation, int seed);

        vector<double> generateTimeSeries(int size) override;
};

#endif