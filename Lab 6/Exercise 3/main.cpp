#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

int main() {
    int N;
    cout << "Enter N: ";
    cin >> N;

    vector<double> v(N);

    cout << "Enter " << N << " numbers: ";
    for (int i = 0; i < N; i++) {
        cin >> v[i];
    }

    // mean
    double sum = 0;
    for (double x : v) {
        sum += x;
    }
    double mean = sum / N;

    // max and min
    double maxVal = v[0];
    double minVal = v[0];

    for (double x : v) {
        if (x > maxVal) maxVal = x;
        if (x < minVal) minVal = x;
    }

    // RMS
    double sumSquares = 0;
    for (double x : v) {
        sumSquares += x * x;
    }
    double rms = sqrt(sumSquares / N);

    // standard deviation
    double varianceSum = 0;
    for (double x : v) {
        varianceSum += (x - mean) * (x - mean);
    }
    double stddev = sqrt(varianceSum / N);

    // output
    cout << "Mean: " << mean << endl;
    cout << "Maximum: " << maxVal << endl;
    cout << "Minimum: " << minVal << endl;
    cout << "RMS: " << rms << endl;
    cout << "Standard Deviation: " << stddev << endl;

    return 0;
}