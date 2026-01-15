#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <iomanip>
#include <sstream>
using namespace std;

class MathError {
private:
    string message;
public:
    MathError(string message) {
        this->message = message;
    }
    string getMessage() const { 
        return "Math Error: " + message; 
    }
};

class Equation {
public:
    virtual void solve() const = 0;
    virtual string toString() const = 0;
    virtual ~Equation() {}
};

class LinearEquation : public Equation {
private:
    double a, b;
public:
    LinearEquation(double a, double b){
        this->a = a;
        this->b = b;
    }

    string toString() const override {
        stringstream ss;  // to avoid trailing 0s in the formatting, make it look cleaner
        ss << a << "x";
        ss << " + ";
        if (b < 0) {
            ss << "(" << b << ")";
        }
        else {
            ss << b;
        }
        ss << " = 0";
        return ss.str();
    }

    void solve() const override {
        cout << "Solving: " << toString() << '\n';

        if (a == 0) {
            if (b == 0) 
                throw MathError("Infinite solutions.");
            else        
                throw MathError("No solution.");
        }

        double x = -b / a;

        cout << fixed << setprecision(1);
        cout << " -> Result: x = " << x << '\n';
    }
};

class QuadraticEquation : public Equation {
private:
    double a, b, c;
public:
    QuadraticEquation(double a, double b, double c){
        this->a = a;
        this->b = b;
        this->c = c;
    }

    string toString() const override {
        stringstream ss;   // same as previous mentioning
        ss << a << "x^2";
        ss << " + ";
        if (b < 0) 
            ss << "(" << b << ")";
        else      
            ss << b;
        ss << "x";
        ss << " + ";
        if (c < 0) 
            ss << "(" << c << ")";
        else       
            ss << c;
        ss << " = 0";
        return ss.str();
    }

    void solve() const override {
        cout << "Solving: " << toString() << '\n';

        if (a == 0) {
            cout << " -> Coefficient 'a' is 0. Switching to Linear Solver...\n\n";
            LinearEquation linearEq(b, c);
            linearEq.solve();
            return; 
        }

        double delta = (b * b) - (4 * a * c);

        cout << fixed << setprecision(1);

        if (delta > 0) {
            double x1 = (-b + sqrt(delta)) / (2 * a);
            double x2 = (-b - sqrt(delta)) / (2 * a);
            cout << " -> Real Roots: x1 = " << x1 << ", x2 = " << x2 << '\n';
        }
        else {
            if (delta == 0) {
                double x = -b / (2 * a);
                cout << " -> Double Root: x = " << x << '\n';
            }
            else {
                double realPart = -b / (2 * a);
                double imagPart = sqrt(abs(delta)) / (2 * a);

                cout << " -> Complex Roots: " << '\n';
                cout << "    x1 = " << realPart << " + " << imagPart << "i" << '\n';
                cout << "    x2 = " << realPart << " - " << imagPart << "i" << '\n';
            }
        }
    }
};

int main() {
    vector<Equation*> equations;

    equations.push_back(new QuadraticEquation(1, -3, 2));
    equations.push_back(new QuadraticEquation(1, 1, 1));
    equations.push_back(new QuadraticEquation(0, 0, 1));
    equations.push_back(new LinearEquation(2, -5));
    equations.push_back(new LinearEquation(0, 5));
    equations.push_back(new LinearEquation(0, 0));

    cout << "--- Advanced Equation Solver ---" << '\n';

    for (auto i = 0; i < equations.size(); i++) {
        try {
            equations[i]->solve();
        }
        catch (const MathError& e) {
            cerr << " -> [EXCEPTION] " << e.getMessage() << '\n';
        }
        catch (...) {
            cerr << " -> [UNKNOWN EXCEPTION]" << '\n';
        }
        cout << "--------------------------------" << '\n';
    }

    for (auto eq : equations) delete eq;
    equations.clear();

    return 0;
}