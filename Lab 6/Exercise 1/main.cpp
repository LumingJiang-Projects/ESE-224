#include <iostream>
#include <vector>
using namespace std;

void printVector(vector<int> v) {
    cout << "{ ";
    for (int x : v) {
        cout << x << " ";
    }
    cout << "}" << endl;
}

int main() {
    // vector(5)
    vector<int> v(5);
    cout << "After vector(5): v = ";
    printVector(v);

    // size()
    cout << "After size(): " << v.size() << endl;

    // empty()
    cout << "After empty(): " << (v.empty() ? "true" : "false") << endl;

    // reserve(10)
    v.reserve(10);
    cout << "After reserve(10): size = " << v.size()
         << " (capacity >= " << v.capacity() << ")" << endl;

    // operator[]
    v[1] = 42;
    cout << "After operator[1] = 42: v = ";
    printVector(v);

    // at()
    cout << "After at(2): " << v.at(2) << endl;

    // front()
    cout << "After front(): " << v.front() << endl;

    // back()
    cout << "After back(): " << v.back() << endl;

    // push_back()
    v.push_back(99);
    cout << "After push_back(99): v = ";
    printVector(v);

    // pop_back()
    v.pop_back();
    cout << "After pop_back(): v = ";
    printVector(v);

    // resize(3)
    v.resize(3);
    cout << "After resize(3): v = ";
    printVector(v);

    // size() again
    cout << "After size(): " << v.size() << endl;

    // empty() again
    cout << "After empty(): " << (v.empty() ? "true" : "false") << endl;

    return 0;
}