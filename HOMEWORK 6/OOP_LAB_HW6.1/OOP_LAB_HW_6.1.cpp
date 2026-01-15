#include <iostream>
#include <cmath>
using namespace std;

class Complex {
private:
    double real;
    double imag;

public:
    Complex(double real = 0.0, double imag = 0.0){
        this->real = real;
        this->imag = imag;
    }

    double getReal() const {
        return real;
    }

    double getImag() const {
        return imag;
    }

    Complex operator+(const Complex& other) const {
        return Complex(real + other.real, imag + other.imag);
    }

    double operator~() const {
        return sqrt(real * real + imag * imag);
    }

    Complex operator^(int exponent) const {
        if (exponent == 0) 
            return Complex(1, 0);

        if (exponent < 0) {
            cerr << "Warning: Negative exponents not supported in this basic implementation.\n";
            return Complex();
        }

        Complex base = *this;
        Complex result(1, 0);

        for (int i = 0; i < exponent; i++) {
            //(a + bi)(c + di) = (ac + ad*i + bc*i - bd) = (ac - bd) + (ad + bc)i

            double re = result.real * base.real - result.imag * base.imag;
            double im = result.real * base.imag + result.imag * base.real;

            result.real = re;
            result.imag = im;
        }
        return result;
    }

    void print() const {
        cout << real;
        if (imag >= 0)
            cout << " + " << imag << "i";
        else
            cout << " - " << -imag << "i";
    }
};


int main(){
    Complex c1(3, 4);  // 3 + 4i
    Complex c2(1, -2); // 1 - 2i

    cout << "--- Initial Numbers ---" << endl;
    cout << "c1 = "; c1.print(); cout << endl;
    cout << "c2 = "; c2.print(); cout << endl;
    cout << endl;

    // 1. Test Sum (+)
    Complex sum = c1 + c2;
    cout << "--- Test Sum (+) ---" << endl;
    cout << "c1 + c2 = ";
    sum.print();
    cout << endl;
    // Expected: (3+1) + (4-2)i = 4 + 2i
    
    cout << endl;

    // 2. Test Absolute Value (~)
    // sqrt(9 + 16) = sqrt(25) = 5
    double modulus = ~c1;
    cout << "--- Test Modulus (~) ---" << endl;
    cout<< "| c1 | = " << modulus << endl;
    
    cout << endl;

    // 3. Test Power (^)
    // (3 + 4i)^2 = (9 + 12i + 12i - 16) = -7 + 24i
    Complex squared = c1 ^ 2;
    cout << "--- Test Power (^) ---" << endl;
    cout << "c1^2 = ";
    squared.print(); cout << endl;

    cout << endl;

    // Optional: Test power of 3
    Complex cubed = c2 ^ 3;
    cout << "c2^3 = ";
    cubed.print(); 
    cout << endl;

	return 0;
}