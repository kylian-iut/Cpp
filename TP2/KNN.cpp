#include "headers/KNN.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <map>
#include <numeric>
#include <stdexcept>
#include <utility>

#define M_PI 3.14159265358979323846

double euclidiean_distance(const vector<double> serie1, const vector<double> serie2){
    if (serie1.size() != serie2.size()) throw invalid_argument("La distance euclidienne requiert deux series de meme longueur.");
    
    double sum = 0.0;
    for (size_t i = 0; i < serie1.size(); ++i){
        const double difference = serie1[i] - serie2[i];
        sum += difference*difference;
    }
    return sqrt(sum);
}

double dtw_distance(const vector<double>& serie1, const vector<double>& serie2){
    if (serie1.empty() || serie2.empty()) {
        if (serie1.empty() && serie2.empty()) return 0.0;
        return numeric_limits<double>::infinity();
    };

    const double INF = numeric_limits<double>::infinity();
    const size_t n = serie1.size();
    const size_t m = serie2.size();

    vector<vector<double>> dp(
        n+1, vector<double>(m+1, INF));
    dp[0][0] = 0.0;

    for(size_t i = 1; i <= n; ++i){
        for (size_t j = 1; j <= m; ++j){
            const double difference = serie1[i-1]- serie2[j-1];
            const double cost = difference * difference;
            dp[i][j] = cost + min({
                dp[i-1][j],
                dp[i][j-1],
                dp[i-1][j-1]               
            });
        }
    }
    return sqrt(dp[n][m]);
}

double edr_distance(const vector<double>& x,
                    const vector<double>& y,
                    double epsilon) {
    if (epsilon < 0.0)
        throw invalid_argument("Epsilon doit etre positif ou nul.");

    const size_t n = x.size();
    const size_t m = y.size();

    vector<vector<double>> dp(
        n + 1, vector<double>(m + 1, 0.0));

    for (size_t i = 0; i <= n; ++i) dp[i][0] = static_cast<double>(i);
    for (size_t j = 0; j <= m; ++j) dp[0][j] = static_cast<double>(j);

    for (size_t i = 1; i <= n; ++i) {
        for (size_t j = 1; j <= m; ++j) {
            const double substitution = (abs(x[i - 1] - y[j - 1]) <= epsilon)
                                      ? 0.0 : 1.0;
            dp[i][j] = min({
                dp[i - 1][j] + 1.0,
                dp[i][j - 1] + 1.0,
                dp[i - 1][j - 1] + substitution
            });
        }
    }
    return dp[n][m];
}

KNN::KNN(int _k, const string& mesure):
    k(_k), similarity_measure(mesure){
        if (_k <= 0) throw invalid_argument("La valeur de k doit être plus grand que 0.");
        if (mesure != "dtw" && mesure != "dtw_distance" && mesure != "edr_distance" && mesure !="edr"
            && mesure != "euclidean_distance") throw invalid_argument("Mesure inconnue : "+mesure);
    }

double KNN::distance(const vector<double>& serie1, const vector<double>& serie2) const {
    if (similarity_measure == "edr" || similarity_measure == "edr_distance"){
        return edr_distance(serie1,serie2);
    }
    if (similarity_measure == "dtw " || similarity_measure == "dtw_distance"){
        return dtw_distance(serie1, serie2);
    }
    return euclidiean_distance(serie1, serie2);
}

int KNN::predict(const TimeSeriesDataset& trainData, const vector<double>& series) const {
    const auto& trainingSeries = trainData.getData();
    const auto& labels = trainData.getLabels();

    if (trainingSeries.empty()) throw invalid_argument("La serie d'entrainement de doit pas etre vide.");
    if (labels.size() != trainingSeries.size()) throw invalid_argument("Chaque echantillon d'entrainement doit avoir un label.");
    
    vector<pair<double, int>> neighbors;
    neighbors.reserve(trainingSeries.size());

    for (size_t i = 0; i < trainingSeries.size(); ++i)
        neighbors.emplace_back(distance(series, trainingSeries[i]), labels[i]);

    sort(neighbors.begin(), neighbors.end(),
              [](const auto& a, const auto& b) { return a.first < b.first; });

    const size_t neighborCount = min(static_cast<size_t>(k), neighbors.size());

    map<int, int> votes;
    for (size_t i = 0; i < neighborCount; ++i)
        ++votes[neighbors[i].second];

    // En cas d'egalite, map garantit un choix deterministe : le plus petit label.
    int bestLabel = votes.begin()->first;
    int bestVotes = -1;
    for (const auto& vote : votes) {
        if (vote.second > bestVotes) {
            bestVotes = vote.second;
            bestLabel = vote.first;
        }
    }
    return bestLabel;
}

double KNN::evaluate(const TimeSeriesDataset& trainData,
                     const TimeSeriesDataset& testData,
                     const vector<int>& ground_truth) const {
    const auto& testSeries = testData.getData();

    if (testSeries.size() != ground_truth.size()) throw invalid_argument("Le nombre de labels ground_truth doit correspondre au nombre de tests.");
    if (ground_truth.empty()) throw invalid_argument("Impossible de calculer l'accuracy sur un test vide.");

    size_t correct = 0;
    for (size_t i = 0; i < testSeries.size(); ++i) {
        if (predict(trainData, testSeries[i]) == ground_truth[i])
            ++correct;
    }
    return static_cast<double>(correct) / static_cast<double>(ground_truth.size());
}