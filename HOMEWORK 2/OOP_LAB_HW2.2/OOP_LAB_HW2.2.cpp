#include <iostream>
#include <cmath>
using namespace std;

struct nrComplex {
	double a;
	double b;
};

double absoluteValue(float a) {
	if (a < 0)
		return -a;
	else
		return a;
}

double absoluteValue(const nrComplex& z) {
	double squaredSum = (z.a * z.a) + (z.b * z.b);
	return sqrt(squaredSum);
}

int main() {
	cout << "--- Testing Real Number Absolute Value ---" << endl;
	double a;
	cout << "Input the real number value: "; cin >> a;
	cout << "Absolute value of the real number is: " << absoluteValue(a) << endl;
	cout << endl << endl;
	cout << "--- Testing Complex Number Absolute Value ---" << endl;
	nrComplex z;
	cout << "Input the real part of the complex number: "; cin >> z.a;
	cout << "Input the imaginary part of the complex number: "; cin >> z.b;
	cout << "Absolute value of the complex number is: " << absoluteValue(z) << endl;

	return 0;
}