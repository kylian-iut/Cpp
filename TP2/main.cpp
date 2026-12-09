#include "headers/SinWaveGenerator.h"
#include "headers/StepGenerator.h"
#include "headers/GaussianGenerator.h"
#include "headers/TimeSeriesDataset.h"
#include "headers/KNN.h"

#include <iostream>
#include <vector>

using namespace std;

int main() {
    // znormalize = false, isTrain = true/false, comme dans l'enonce.
    TimeSeriesDataset trainData(false, true), testData(false, false);

    GaussianGenerator gsg;
    SinWaveGenerator svg;
    StepGenerator stg;

    vector<double> gaussian1 = gsg.generateTimeSeries(11);
    trainData.addTimeSeries(gaussian1, 0);
    vector<double> gaussian2 = gsg.generateTimeSeries(11);
    trainData.addTimeSeries(gaussian2, 0);

    vector<double> sin1 = svg.generateTimeSeries(11);
    trainData.addTimeSeries(sin1, 1);
    vector<double> sin2 = svg.generateTimeSeries(11);
    trainData.addTimeSeries(sin2, 1);

    vector<double> step1 = stg.generateTimeSeries(11);
    trainData.addTimeSeries(step1, 2);
    vector<double> step2 = stg.generateTimeSeries(11);
    trainData.addTimeSeries(step2, 2);

    vector<int> ground_truth;

    testData.addTimeSeries(gsg.generateTimeSeries(11));
    ground_truth.push_back(0);

    testData.addTimeSeries(svg.generateTimeSeries(11));
    ground_truth.push_back(1);

    testData.addTimeSeries(stg.generateTimeSeries(11));
    ground_truth.push_back(2);

    KNN knn_1(1, "dtw");
    cout << "Accuracy KNN (k=1, DTW) : "
         << knn_1.evaluate(trainData, testData, ground_truth) << endl;

    KNN knn_2(2, "euclidean_distance");
    cout << "Accuracy KNN (k=2, Euclidienne) : "
         << knn_2.evaluate(trainData, testData, ground_truth) << endl;

    KNN knn_3(3, "euclidean_distance");
    cout << "Accuracy KNN (k=3, Euclidienne) : "
         << knn_3.evaluate(trainData, testData, ground_truth) << endl;

    KNN knn_4(3, "edr");
    cout << "Accuracy KNN (k=4, EDR) : "
         << knn_4.evaluate(trainData, testData, ground_truth) << endl;

    return 0;
}
