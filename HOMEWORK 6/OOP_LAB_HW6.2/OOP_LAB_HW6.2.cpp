#include <iostream>
using namespace std;

class Complex {
private:
    double real;
    double imag;

public:
    
    Complex(double real = 0.0, double imag = 0.0) {
        this->real = real;
        this->imag = imag;
    }

    Complex operator+(const Complex& other) const {
        return Complex(real + other.real, imag + other.imag);
    }

    void print() const {
        cout << real;
        if (imag >= 0) 
            cout << " + " << imag << "i";
        else 
            cout << " - " << -imag << "i";
    }
};

int main() {
    Complex complexNumber1(3, 4);  // 3 + 4i
    Complex complexNumber2(1, 2);  // 1 + 2i

    Complex complexNumber3 = complexNumber1 + complexNumber2;

    cout << "Result: ";
    complexNumber3.print(); // Expected: 4 + 6i
    cout << endl;

    return 0;
}