#include <iostream>
#include <cmath>
using namespace std;

int addInt(int a, int b) {
	return a + b;
}
int diffInt(int a, int b) {
	return a - b;
}
int multiplyInt(int a, int b) {
	return a * b;
}
int divInt(int a, int b) {
	if (b == 0)
		throw 1; //division by 0
	else
		return a / b;
}

double addDouble(double a, double b) {
	return a + b;
}
double diffDouble(double a, double b) {
	return a - b;
}
double multiplyDouble(double a, double b) {
	return a * b;
}
double divDouble(double a, double b) {
	if (b == 0)
		throw 1; //division by 0
	else
		return a / b;
}

int operate(int a, int b, int (*f)(int, int)) {
	int result;
	try {
		result = f(a, b);
	}
	catch (const int& e) {
		if(e==1)
			cerr << "ERROR: DIVISION BY 0" << endl;
		throw;
	}
	return result;
}

double operate(double a, double b, double (*f)(double, double)) {
	double result;
	try {
		result = f(a, b);
	}
	catch (const int& e) {
		if (e == 1)
			cerr << "ERROR: DIVISION BY 0" << endl;
		throw;
	}
	return result;
}

int main() {
	int a, b;
	cout << "--- INTEGER OPERATIONS ---" << endl;
	cout << "a="; cin >> a;
	cout << "b="; cin >> b;
	try {
		cout << "Integer addition: " << operate(a, b, addInt) << endl;
		cout << "Integer difference: " << operate(a, b, diffInt) << endl;
		cout << "Integer multiplication: " << operate(a, b, multiplyInt) << endl;
		cout << "Integer division: " << operate(a, b, divInt) << endl;
	}
	catch (...) {
		cerr << "INTEGER OPERATION FAILED!" << endl;
	}

	double x, y;
	cout << "\n--- DOUBLE OPERATIONS ---" << endl;
	cout << "x="; cin >> x;
	cout << "y="; cin >> y;
	try {
		cout << "Double addition: " << operate(x, y, addDouble) << endl;
		cout << "Double difference: " << operate(x, y, diffDouble) << endl;
		cout << "Double multiplication: " << operate(x, y, multiplyDouble) << endl;
		cout << "Double division: " << operate(x, y, divDouble) << endl;
	}
	catch (...) {
		cerr << "DOUBLE OPERATION FAILED!" << endl;
	}

	return 0;
}