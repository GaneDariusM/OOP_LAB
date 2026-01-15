#include <iostream>
#include <cmath>
using namespace std;

class ComplexNumber {
private:
    float real;
    float imag;

public:
    ComplexNumber(float real = 0, float imag = 0){
        this->real = real;
        this->imag = imag;
    }

    float getModulus() const {
        return sqrt(real * real + imag * imag);
    }

    void print() const {
        cout << "(" << real << " + " << imag << "i)";
    }

    bool operator>(const ComplexNumber& other) const {
        return this->getModulus() > other.getModulus();
    }

    bool operator<(const ComplexNumber& other) const {
        return this->getModulus() < other.getModulus();
    }
};

class NumberComparator {
public:
    template <typename T>
    static void compareValues(T a, T b) {
        if (a > b) {
            cout << "Result: The first value is larger (by module).\n";
        }
        else 
            if (a < b) {
                cout << "Result: The second value is larger (by module).\n";
            }
            else {
                cout << "Result: Both values have equal modules.\n";
            }
    }
};

int main() {
    float f1 = 10.5;
    float f2 = 5.2;

    cout << "Comparing Floats: " << f1 << " vs " << f2 << '\n';
    NumberComparator::compareValues(f1, f2);

    cout << "-------------------------------------------\n";

    ComplexNumber c1(3.0, 4.0);
    ComplexNumber c2(1.0, 1.0); 

    cout << "Comparing Complex Numbers: ";
    c1.print();
    cout << " vs ";
    c2.print();
    cout << "\n";

    NumberComparator::compareValues(c1, c2);

    cout << "-------------------------------------------\n";

    ComplexNumber c3(3.0, 4.0);
    ComplexNumber c4(3.0, 4.0);

    cout << "Comparing Complex Numbers: ";
    c3.print();
    cout << " vs ";
    c4.print();
    cout << '\n';

    NumberComparator::compareValues(c3, c4);

    return 0;
}