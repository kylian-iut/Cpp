#ifndef KNN_H
#define KNN_H

#include "TimeSeriesDataset.h"
#include <string>
#include <cmath>
#include <stdexcept>

using namespace std;

double euclidean_distance(const vector<double>& serie1,
                          const vector<double>& serie2);
double dtw_distance(const vector<double>& serie1,
                    const vector<double>& serie2);
double edr_distance(const vector<double>& serie1,
                    const vector<double>& serie2,
                    double epsilon = 1.0);

class KNN {
    private:
        int k;
        string similarity_measure;
        double distance(const vector<double>& serie1, const vector<double>& serie2) const;
    public:
        KNN(int k, const string& similarity_measure);

        int predict(const TimeSeriesDataset& trainData,
                const vector<double>& series) const;

        double evaluate(const TimeSeriesDataset& trainData,
                        const TimeSeriesDataset& testData,
                        const vector<int>& ground_truth) const;
};

#endif