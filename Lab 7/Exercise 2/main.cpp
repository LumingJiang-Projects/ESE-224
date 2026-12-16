#include <iostream>
#include <vector>
using namespace std;

class Polynomial {
private:
    vector<int> coeffs;

public:
    Polynomial() {
        coeffs.push_back(0);
    }

    Polynomial(int n) {
        coeffs.resize(n + 1, 0);
    }
// Copy constructor
    friend ostream& operator<<(ostream& os, const Polynomial& p) {
        int deg = p.coeffs.size() - 1;
        for (int i = deg; i >= 0; i--) {
            os << p.coeffs[i];
            if (i > 0)
                os << "X^" << i << " + ";
        }
        return os;
    }
// Input operator
    friend istream& operator>>(istream& is, Polynomial& p) {
        for (int i = 0; i < p.coeffs.size(); i++) {
            is >> p.coeffs[i];
        }
        return is;
    }
// Arithmetic operators
    Polynomial operator+(const Polynomial& other) {
        int n = max(coeffs.size(), other.coeffs.size());
        Polynomial result(n - 1);

        for (int i = 0; i < n; i++) {
            int a = (i < coeffs.size()) ? coeffs[i] : 0;
            int b = (i < other.coeffs.size()) ? other.coeffs[i] : 0;
            result.coeffs[i] = a + b;
        }
        return result;
    }
// Subtraction operator
    Polynomial operator-(const Polynomial& other) {
        int n = max(coeffs.size(), other.coeffs.size());
        Polynomial result(n - 1);

        for (int i = 0; i < n; i++) {
            int a = (i < coeffs.size()) ? coeffs[i] : 0;
            int b = (i < other.coeffs.size()) ? other.coeffs[i] : 0;
            result.coeffs[i] = a - b;
        }
        return result;
    }
// Multiplication operator
    Polynomial operator*(const Polynomial& other) {
        int n = coeffs.size() + other.coeffs.size() - 2;
        Polynomial result(n);

        for (int i = 0; i < coeffs.size(); i++) {
            for (int j = 0; j < other.coeffs.size(); j++) {
                result.coeffs[i + j] += coeffs[i] * other.coeffs[j];
            }
        }
        return result;
    }

    void addConstant(int c) {
        coeffs[0] += c;
    }

    void subtractConstant(int c) {
        coeffs[0] -= c;
    }

    Polynomial& operator=(const Polynomial& other) {
        coeffs = other.coeffs;
        return *this;
    }

    bool operator==(const Polynomial& other) {
        return coeffs == other.coeffs;
    }

    bool operator!=(const Polynomial& other) {
        return !(*this == other);
    }
};

int main() {
    int n;

    cout << "Enter degree n: ";
    cin >> n;

    Polynomial p1(n), p2(n);

    cout << "Enter coefficients for p1 (from constant to X^n): ";
    cin >> p1;

    cout << "Enter coefficients for p2 (from constant to X^n): ";
    cin >> p2;

    // 1 + p1
    Polynomial sum = p1;
    sum.addConstant(1);
    cout << "\nOperation: 1 + (" << p1 << ")\n";
    cout << "Output: " << sum << endl << endl;

    // p1 - 1
    Polynomial diff = p1;
    diff.subtractConstant(1);
    cout << "Operation: (" << p1 << ") - 1\n";
    cout << "Output: " << diff << endl << endl;

    // multiplication
    Polynomial prod = p1 * p2;
    cout << "Operation: (" << p1 << ") * (" << p2 << ")\n";
    cout << "Output: " << prod << endl << endl;

    // assignment + equality
    Polynomial copy;
    copy = prod;
    cout << "Operation: Copy (" << prod << ") using assign (=)\n";
    cout << "Output: Operation == (" << prod << "): ";
    if (copy == prod)
        cout << "Equal\n\n";

    // inequality
    Polynomial one(0);
    one.addConstant(1);

    cout << "Operation: 1 != (" << p1 << ")\n";
    cout << "Output: ";
    if (one != p1)
        cout << "Not equal\n";

    return 0;
}