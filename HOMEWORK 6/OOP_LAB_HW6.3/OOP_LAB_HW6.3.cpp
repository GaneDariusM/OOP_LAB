#include <iostream>
#include <cmath>
using namespace std;

class ComplexNumber {
private:
    double real;
    double imag;

public:
    ComplexNumber(double real = 0.0, double imag = 0.0) {
        this->real = real;
        this->imag = imag;
    }

    bool operator<(const ComplexNumber& other) const {
        double number1Modulus = (real * real) + (imag * imag);
        double number2Modulus = (other.real * other.real) + (other.imag * other.imag);

        return number1Modulus < number2Modulus; //we can skip the sqrt computation of the modulus
    }

    void print() const {
        cout << real;
        if (imag >= 0) 
            cout << " + " << imag << "i";
        else 
            cout << " - " << -imag << "i";
    }

    double getModulus() const {
        return sqrt(real * real + imag * imag);
    }
};

int main() {
    ComplexNumber c1(3, 4); // Modulus = sqrt(9+16) = 5
    ComplexNumber c2(1, 1); // Modulus = sqrt(1+1) = 1.414...

    cout << "c1: "; c1.print();
    cout << " (Modulus: " << c1.getModulus() << ")" << endl;

    cout << "c2: "; c2.print();
    cout << " (Modulus: " << c2.getModulus() << ")" << endl;
    cout << endl;

    if (c2 < c1) {
        cout << "Result: c2 is smaller than c1." << endl;
    }
    else {
        cout << "Result: c2 is NOT smaller than c1." << endl;
    }

    // Inverse test
    if (c1 < c2) {
        cout << "Result: c1 is smaller than c2." << endl;
    }
    else {
        cout << "Result: c1 is NOT smaller than c2." << endl;
    }

    return 0;
}