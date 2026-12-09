#ifndef TIME_SERIES_DATASET_H
#define TIME_SERIES_DATASET_H

#include <vector>

using namespace std;

class TimeSeriesDataset {
private:
    bool znormalize;
    bool isTrain;
    vector<vector<double>> data;
    vector<int> labels;
    int maxLength;
    int numberOfSamples;

    vector<double> normalizeSeries(const vector<double>& series) const;

public:
    explicit TimeSeriesDataset(bool normalize = false, bool training = true);

    void addTimeSeries(const vector<double>& series, int label = 0);

    const vector<vector<double>>& getData() const;
    const vector<int>& getLabels() const;
    int getMaxLength() const;
    int getNumberOfSamples() const;
    bool isTrainingSet() const;
};

#endif
