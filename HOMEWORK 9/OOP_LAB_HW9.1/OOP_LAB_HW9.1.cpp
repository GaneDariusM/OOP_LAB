#include <iostream>
#include <vector>
#include <string> 
using namespace std;

class Vehicle {
protected:
    string name; 

public:
    Vehicle(string name = "") {
        this->name = name;
    }

    virtual void start() = 0;
};

class Rocket : public Vehicle {
public:
    Rocket(string name){
        this->name = name;
    }

    void start() {
        cout << "start " << name << endl;
    }
};

class Car : public Vehicle {
public:
    Car(string name) {
        this->name = name;
    }
    void start() {
        cout << "start " << name << endl;
    }
};

int main() {
    vector<Vehicle*> vehicles;

    vehicles.push_back(new Car("red car"));
    vehicles.push_back(new Car("awesome car"));
    vehicles.push_back(new Rocket("NASA rocket"));

    for (auto element : vehicles) {
        element->start();
    }

    return 0;
}