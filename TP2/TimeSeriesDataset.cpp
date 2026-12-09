#include "headers/TimeSeriesDataset.h"

#include <cmath>
#include <numeric>

TimeSeriesDataset::TimeSeriesDataset(bool normalize, bool training)
    : znormalize(normalize), isTrain(training), maxLength(0), numberOfSamples(0) {}

vector<double> TimeSeriesDataset::normalizeSeries(
    const vector<double>& series) const {
    if (series.empty()) return {};

    const double mean = accumulate(series.begin(), series.end(), 0.0) / static_cast<double>(series.size());

    double squaredSum = 0.0;
    for (double value : series) {
        const double difference = value - mean;
        squaredSum += difference * difference;
    }

    // Ecart-type de population, conforme a la normalisation Z.
    const double standardDeviation =
        sqrt(squaredSum / static_cast<double>(series.size()));

    vector<double> normalized;
    normalized.reserve(series.size());

    if (standardDeviation == 0.0) {
        normalized.assign(series.size(), 0.0);
    } else {
        for (double value : series)
            normalized.push_back((value - mean) / standardDeviation); // Formule de normalisation
    }
    return normalized;
}

void TimeSeriesDataset::addTimeSeries(const vector<double>& series, int label) {
    vector<double> stored = znormalize ? normalizeSeries(series) : series;
    data.push_back(move(stored));
    if (isTrain) labels.push_back(label);
    maxLength = max(maxLength, static_cast<int>(series.size()));
    numberOfSamples = static_cast<int>(data.size());
}

const vector<vector<double>>& TimeSeriesDataset::getData() const {
    return data;
}

const vector<int>& TimeSeriesDataset::getLabels() const {
    return labels;
}

int TimeSeriesDataset::getMaxLength() const { return maxLength; }
int TimeSeriesDataset::getNumberOfSamples() const { return numberOfSamples; }
bool TimeSeriesDataset::isTrainingSet() const { return isTrain; }