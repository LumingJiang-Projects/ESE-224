#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v;
    int x;

    cout << "Enter integers (non-number to stop): ";

    // input loop
    while (cin >> x) {
        v.push_back(x);
    }

    // clear error so program continues
    cin.clear();

    // print original
    cout << "Original vector: ";
    for (int n : v) cout << n << " ";
    cout << endl;

    // bubble sort
    for (int i = 0; i < v.size(); i++) {
        for (int j = 0; j < v.size() - 1; j++) {
            if (v[j] > v[j + 1]) {
                swap(v[j], v[j + 1]);
            }
        }
    }

    // print sorted
    cout << "Sorted vector: ";
    for (int n : v) cout << n << " ";
    cout << endl;

    return 0;
}