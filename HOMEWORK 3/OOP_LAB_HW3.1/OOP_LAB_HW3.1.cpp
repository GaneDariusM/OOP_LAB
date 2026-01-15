#include <iostream>
using namespace std;

class Rectangle {
private:
	double length;
	double width;

public:
	Rectangle(const double& length, const double& width) {
		this->length = length;
		this->width = width;
	}

	double getLength() const {
		return length;
	}

	double getWidth() const {
		return width;
	}
};

class RectangleHelper {
public:
	static double calculatePerimeter(const Rectangle& rectangle) {
		return 2 * (rectangle.getLength() + rectangle.getWidth());
	}

	static double calculateArea(const Rectangle& rectangle) {
		return rectangle.getLength() * rectangle.getWidth();
	}

	static void comparePerimeters(const Rectangle& r1, const Rectangle& r2) {
		double p1 = calculatePerimeter(r1);
		double p2 = calculatePerimeter(r2);

		cout << "\n--- Perimeter Comparison ---\n";
		cout << "Rectangle 1 perimeter: " << p1 << endl;
		cout << "Rectangle 2 perimeter: " << p2 << endl;
		if (p1 > p2) {
			cout << "*Rectangle 1 has a larger perimeter*" << endl;
		}
		else if (p1 < p2) {
			cout << "*Rectangle 2 has a larger perimeter*" << endl;
		}
		else {
			cout << "*Perimeters are equal*" << endl;
		}
	}

	static void compareaAreas(const Rectangle& r1, const Rectangle& r2) {
		double a1 = calculateArea(r1);
		double a2 = calculateArea(r2);

		cout << "\n--- Area Comparison ---\n";
		cout << "Rectangle 1 area: " << a1 << endl;
		cout << "Rectangle 2 area: " << a2 << endl;
		if (a1 > a2) {
			cout << "*Rectangle 1 has a larger area*" << endl;
		}
		else if (a1 < a2) {
			cout << "*Rectangle 2 has a larger area*" << endl;
		}
		else {
			cout << "*Areas are equal*" << endl;
		}
	}
};

int main() {
	Rectangle* r1 = new Rectangle(5.0, 3.0);
	Rectangle* r2 = new Rectangle(6.0, 2.5);

	cout << "Rectangle 1 dimensions: L = " << r1->getLength() << ", W = " << r1->getWidth() << endl;
	cout << "Rectangle 2 dimensions: L = " << r2->getLength() << ", W = " << r2->getWidth() << endl;

	cout << "\n--- Perimeter and Area calculations ---\n";
	cout << "Rectangle 1 perimeter: " << RectangleHelper::calculatePerimeter(*r1) << endl;
	cout << "Rectangle 2 perimeter: " << RectangleHelper::calculatePerimeter(*r2) << endl;

	cout << "Rectangle 1 area: " << RectangleHelper::calculateArea(*r1) << endl;
	cout << "Rectangle 2 area: " << RectangleHelper::calculateArea(*r2) << endl;

	cout << "\n--- Perimeter and Area comparisons ---\n";
	RectangleHelper::comparePerimeters(*r1, *r2);
	RectangleHelper::compareaAreas(*r1, *r2);
	return 0;
}