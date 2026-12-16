#include <iostream>
#include <vector>
#include <sstream>
using namespace std;

class Imaginary {
private:
    double real;
    double imag;

public:
    Imaginary() : real(0), imag(0) {}
    Imaginary(double r, double i) : real(r), imag(i) {}

    // Arithmetic
    Imaginary operator+(const Imaginary& o) const {
        return Imaginary(real + o.real, imag + o.imag);
    }

    Imaginary operator-(const Imaginary& o) const {
        return Imaginary(real - o.real, imag - o.imag);
    }

    Imaginary operator*(const Imaginary& o) const {
        return Imaginary(real * o.real - imag * o.imag,
                         real * o.imag + imag * o.real);
    }

    Imaginary operator/(const Imaginary& o) const {
        double denom = o.real * o.real + o.imag * o.imag;
        return Imaginary(
            (real * o.real + imag * o.imag) / denom,
            (imag * o.real - real * o.imag) / denom
        );
    }

    // Comparison
    bool operator==(const Imaginary& o) const {
        return real == o.real && imag == o.imag;
    }

    bool operator!=(const Imaginary& o) const {
        return !(*this == o);
    }

    // Compound
    Imaginary& operator+=(const Imaginary& o) {
        real += o.real;
        imag += o.imag;
        return *this;
    }

    Imaginary& operator-=(const Imaginary& o) {
        real -= o.real;
        imag -= o.imag;
        return *this;
    }

    // Output (PDF format)
    friend ostream& operator<<(ostream& os, const Imaginary& obj) {
        // real
        if (obj.real == (int)obj.real)
            os << (int)obj.real;
        else
            os << obj.real;

        os << " + i";

        // imag
        if (obj.imag < 0) {
            if (obj.imag == (int)obj.imag)
                os << "(" << (int)obj.imag << ")";
            else
                os << "(" << obj.imag << ")";
        } else {
            if (obj.imag == (int)obj.imag)
                os << (int)obj.imag;
            else
                os << obj.imag;
        }

        return os;
    }
};

int main() {
    vector<Imaginary> nums;
    string line;

    cout << "Enter complex numbers (format: a + ib). Press ENTER twice to stop:\n";

    while (true) {
        getline(cin, line);
        if (line.empty()) break;

        stringstream ss(line);
        double r, i;
        char plus, i_char;

        // Expect: real + i imag
        if (ss >> r >> plus >> i_char >> i && plus == '+' && i_char == 'i') {
            nums.push_back(Imaginary(r, i));
        } else {
            cout << "Invalid format. Use: a + ib (e.g., 2 + i5)\n";
        }
    }

    if (nums.size() < 3) {
        cout << "Need at least 3 inputs.\n";
        return 0;
    }

    Imaginary a = nums[0];
    Imaginary b = nums[1];
    Imaginary c = nums[2];

    // Copy
    Imaginary copy = c;
    cout << "Operation: Copy " << c << " using assign (=)\n";
    cout << "Output: Operation == " << c << ": "
         << (copy == c ? "Equal\n\n" : "Not equal\n\n");

    // !=
    cout << "Operation: " << a << " != " << b << "\n";
    cout << "Output: " << (a != b ? "Not equal\n\n" : "Equal\n\n");

    // +
    Imaginary sum = b + c;
    cout << "Operation: (" << b << ") + (" << c << ")\n";
    cout << "Output: " << sum << "\n\n";

    // -
    Imaginary diff = b - c;
    cout << "Operation: (" << b << ") - (" << c << ")\n";
    cout << "Output: " << diff << "\n\n";

    // *
    Imaginary prod = b * c;
    cout << "Operation: (" << b << ") * (" << c << ")\n";
    cout << "Output: " << prod << "\n\n";

    // /
    Imaginary divi = c / c;
    cout << "Operation: (" << c << ") / (" << c << ")\n";
    cout << "Output: " << divi << "\n\n";

    // +=
    Imaginary tempSum = sum;
    tempSum += prod;
    cout << "Operation: (" << sum << ") += (" << prod << ")\n";
    cout << "Output: " << tempSum << "\n\n";

    // -=
    tempSum -= prod;
    cout << "Operation: (" << tempSum + prod << ") -= (" << prod << ")\n";
    cout << "Output: " << tempSum << "\n";

    return 0;
}