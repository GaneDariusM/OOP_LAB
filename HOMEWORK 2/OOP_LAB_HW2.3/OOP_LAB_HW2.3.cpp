#include <iostream>
using namespace std;

double solveEquation(double a, double b) {
	if (a == 0)
		if (b == 0)
			throw 2; //infinitely many solutions for 0*x + 0 = 0
		else
			throw 1; //impossible solution (a=0 & b!=0)
	else
		return -b / a;
}

int main() {
	cout << "--- EQUATION SOLVER ---" << endl;
	cout << "Ecuation form: ax + b = 0" << endl;

	double a, b;
	cout << "a="; cin >> a;
	cout << "b="; cin >> b;
	try {
		cout << "Solution x = " << solveEquation(a, b) << endl;
	}
	catch (const int& e) {
		if (e == 1) {
			cout << "ERROR: Equation is not solvable! (a=0 & b!=0)" << endl;
		}
		else
			if (e == 2) {
				cout << "ERROR: Equation has infinitely many solutions (a=0 & b=0)";
			}
	}
	catch (const exception& e){
		cout << "An unexpected error occured: " << e.what() << endl;
	}
	
	return 0;
}