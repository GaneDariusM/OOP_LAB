#include <iostream>
#include <cmath>
#include <string>
using namespace std;

class QuadraticEquation {
private:
    double a;
    double b;
    double c;
    double delta;

    void calculateDelta() {
        delta = b * b - 4 * a * c;
    }

public:
    QuadraticEquation(const double& a, const double& b, const double& c) {
        this->a = a;
        this->b = b;
        this->c = c;
        calculateDelta();
    }

    void solve() const {
        if (a == 0) {
            cout << "ERROR: The coefficient 'a' is zero. This is a linear equation." << endl;
            if (b != 0) {
                double x = -c / b;
                cout << "Linear solution (x): " << x << endl;
            }
            else if (c == 0) {
                cout << "Infinitely many solutions (0 = 0)." << endl;
            }
            else {
                cout << "Impossible solution" << endl;
            }
            return;
        }
        if (delta > 0) {
            double root1 = (-b + sqrt(delta)) / (2 * a);
            double root2 = (-b - sqrt(delta)) / (2 * a);

            cout << "\nSolutions: Real and Distinct Roots (Delta > 0)" << endl;
            cout << "Root 1 (x1): " << root1 << endl;
            cout << "Root 2 (x2): " << root2 << endl;
        }
        else if (delta == 0) {
            double root = -b / (2 * a);

            cout << "\nSolutions: Real and Equal Root (Delta = 0)" << endl;
            cout << "Root (x): " << root << endl;
        }
        else {
            double realPart = -b / (2 * a);
            double imaginaryPart = sqrt(-delta) / (2 * a);

            cout << "\nSolutions: Complex Conjugate Roots (Delta < 0)" << endl;
            cout << "Root 1 (x1): " << realPart << " + " << imaginaryPart << "i" << endl;
            cout << "Root 2 (x2): " << realPart << " - " << imaginaryPart << "i" << endl;
        }
    }

    void displayEquation() const {
        cout << "\n--- Equation ---" << endl;
        cout << a << "x^2 + " << b << "x + " << c << " = 0" << endl;
        cout << "Delta (b^2 - 4ac): " << delta << endl;
    }
};

int main() {
    //Example 1: Two real distinct roots (x^2 + 3x - 4 = 0 => a=1, b=3, c=-4)
    //Roots are x=1 and x=-4
    QuadraticEquation* eq1 = new QuadraticEquation(1.0, 3.0, -4.0);
    eq1->displayEquation();
    eq1->solve();

    //Example 2: One real equal root (x^2 - 4x + 4 = 0 => a=1, b=-4, c=4)
    //Root is x=2
    QuadraticEquation* eq2 = new QuadraticEquation(1.0, -4.0, 4.0);
    eq2->displayEquation();
    eq2->solve();

    //Example 3: Two complex roots (x^2 + x + 1 = 0 => a=1, b=1, c=1)
    QuadraticEquation* eq3 = new QuadraticEquation(1.0, 1.0, 1.0);
    eq3->displayEquation();
    eq3->solve();

    //Example 4: Linear equation (a=0)
    QuadraticEquation* eq4 = new QuadraticEquation(0.0, 2.0, -6.0); // 2x - 6 = 0 => x=3
    eq4->displayEquation();
    eq4->solve();

    //Example 5: Impossible solution (a=0 & b=0 & c!=0)
    QuadraticEquation* eq5 = new QuadraticEquation(0.0, 0.0, 5.0);
    eq5->displayEquation();
    eq5->solve();

    //Example 6: Infinitely many solutions (a=0 & b=0 & c=0)
    QuadraticEquation* eq6 = new QuadraticEquation(0.0, 0.0, 0.0);
    eq6->displayEquation();
    eq6->solve();

    return 0;
}