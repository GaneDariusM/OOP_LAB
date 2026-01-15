#include <iostream>
#include <vector>
using namespace std;

class Polynomial {
private:
	vector<double> coeffs;

public:
	Polynomial(vector<double> coeffs) {
		this->coeffs = coeffs;
	}

    Polynomial operator+(const Polynomial& other) {
        int max_size = max(coeffs.size(), other.coeffs.size());

        vector<double> result_coeffs(max_size, 0.0);

        for (int i = 0; i < coeffs.size(); i++) {
            result_coeffs[i] += coeffs[i];
        }

        for (int i = 0; i < other.coeffs.size(); i++) {
            result_coeffs[i] += other.coeffs[i];
        }

        return Polynomial(result_coeffs);
    }

    void print() {
        if (coeffs.empty()) {
            cout << "0" << endl;
            return;
        }

        for (int i = 0; i < coeffs.size(); i++) {
            if (i == 0) {
                cout << coeffs[i];
            }
            else {
                if (coeffs[i] >= 0) 
                    cout << " + " << coeffs[i] << "x^" << i;
                else 
                    cout << " - " << -coeffs[i] << "x^" << i;
            }
        }
        cout << endl;
    }
};


int main(){
    Polynomial p1({ 1.0, 2.0, 3.0 }); // P1: 1 + 2x + 3x^2

    Polynomial p2({ 4.0, 0.0, 5.0, 2.0 }); // P2: 4 + 0x + 5x^2 + 2x^3

    cout << "P1: "; p1.print();
    cout << "P2: "; p2.print();
    cout << "-----------------------" << endl;

    Polynomial sum = p1 + p2;

    cout << "Sum: "; sum.print();

    return 0;
}