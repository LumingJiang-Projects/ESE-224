#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v;
    int x;

    cout << "Enter integers (non-number to stop): ";

    while (cin >> x) {
        v.push_back(x);
    }

    cin.clear();

    // Part A: adjacent pairs
    cout << "\nSum of adjacent pairs:" << endl;
    for (int i = 0; i < v.size() - 1; i++) {
        cout << "v[" << i << "] + v[" << i + 1 << "] = "
             << v[i] << " + " << v[i + 1]
             << " = " << v[i] + v[i + 1] << endl;
    }

    // Part B: symmetric pairs
    cout << "\nSymmetric pair sums:" << endl;
    int n = v.size();
    for (int i = 0; i < n; i++) {
        if (i > n - 1 - i) break;

        cout << "v[" << i << "] + v[" << n - 1 - i << "] = "
             << v[i] << " + " << v[n - 1 - i]
             << " = " << v[i] + v[n - 1 - i] << endl;
    }

    return 0;
}