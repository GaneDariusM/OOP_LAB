#include <iostream>
#include <vector>
#include <cmath> 
#include <string>

using namespace std;

class Shape {
public:
    virtual double getArea() = 0;
 
    virtual void draw() = 0;
};


class Circle : public Shape {
private:
    double radius;
public:
    Circle(double radius){
        this->radius = radius;
    }

    double getArea() override {
        return 3.14159 * radius * radius;
    }

    void draw() override {
        cout << "Drawing Circle (r=" << radius << ")\n";
    }
};

class Triangle : public Shape {
private:
    double base;
    double height;
public:
    Triangle(double base, double height){
        this->base = base;
        this->height = height;
    }

    double getArea() override {
        return 0.5 * base * height;
    }

    void draw() override {
        cout << "Drawing Triangle (b=" << base << ", h=" << height << ")\n";
    }
};

class Square : public Shape {
private:
    double side;
public:
    Square(double side){
        this->side = side;
    }

    double getArea() override {
        return side * side;
    }

    void draw() override {
        cout << "Drawing Square (s=" << side << ")\n";
    }
};

int main() {
    vector<Shape*> shapeList;

    shapeList.push_back(new Circle(5.0));
    shapeList.push_back(new Triangle(4.0, 3.0));
    shapeList.push_back(new Square(2.5));
    shapeList.push_back(new Circle(2.0));

    double totalArea = 0.0;

    cout << "--- Shape Inventory ---\n";

    for (unsigned int i = 0; i < shapeList.size(); i++) {
        Shape* currentShape = shapeList.at(i);

        currentShape->draw();

        totalArea += currentShape->getArea();
    }

    cout << "-----------------------\n";
    cout << "Total Area of all shapes: " << totalArea << '\n';

    return 0;
}