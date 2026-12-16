#include <iostream>
#include <vector>
using namespace std;

void printVector(vector<int> v) {
    cout << "{ ";
    for (int x : v) cout << x << " ";
    cout << "}" << endl;
}

int main() {
    vector<int> A = {10, 20, 30, 40, 50};

    cout << "A = ";
    printVector(A);

    // Iterator traversal (sum)
    cout << "-- Iterator traversal (sum) --" << endl;
    int sum = 0;
    for (vector<int>::iterator it = A.begin(); it != A.end(); it++) {
        sum += *it;
    }
    cout << "Sum of A: " << sum << endl;

    // vector(p, q) copy all
    cout << "-- vector(p, q): copy A entirely into B --" << endl;
    vector<int> B(A.begin(), A.end());
    cout << "B = ";
    printVector(B);

    // vector(p, q) partial
    cout << "-- vector(p, q): copy A[1..3] into C --" << endl;
    vector<int> C(A.begin() + 1, A.begin() + 4);
    cout << "C = ";
    printVector(C);

    // assign(p, q)
    cout << "-- assign(p, q): replace D with all elements of A --" << endl;
    vector<int> D;
    cout << "D (before): ";
    printVector(D);

    D.assign(A.begin(), A.end());
    cout << "D (after): ";
    printVector(D);

    // clear()
    cout << "-- clear(): empty D --" << endl;
    D.clear();
    cout << "D (after clear): ";
    printVector(D);

    // insert(p, e)
    cout << "-- insert(p, e): insert 99 before index 2 of A --" << endl;
    A.insert(A.begin() + 2, 99);
    cout << "A (after insert): ";
    printVector(A);

    // erase(p)
    cout << "-- erase(p): erase element at index 1 of A --" << endl;
    A.erase(A.begin() + 1);
    cout << "A (after erase): ";
    printVector(A);

    // erase(p, q)
    cout << "-- erase(p, q): erase A[1..2] --" << endl;
    A.erase(A.begin() + 1, A.begin() + 3);
    cout << "A (after erase range): ";
    printVector(A);

    return 0;
}