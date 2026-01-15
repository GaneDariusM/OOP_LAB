#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <iomanip>
using namespace std;

class Vehicle {
protected:
    string type;
    double speed;

public:
    Vehicle(string type){
        this->type = type;
        this->speed = 0.0;
    }

    virtual ~Vehicle() {}

    void setSpeed(double s) {
        speed = (s < 0) ? 0 : s;
    }

    void changeSpeed(double delta) {
        speed += delta;
        if (speed < 0) speed = 0;
    }

    double getSpeed() const { 
        return speed; 
    }
    string getType() const { 
        return type; 
    }
    bool isStopped() const { 
        return speed == 0.0; 
    }
};

class Bike : public Vehicle { 
public: 
    Bike() : Vehicle("Bike") {} 
};
class Car : public Vehicle {
public: 
    Car() : Vehicle("Car") {} 
};
class Plane : public Vehicle {
public: 
    Plane() : Vehicle("Plane") {} 
};

class VehicleManager {
private:
    vector<Vehicle*> vehicles;
    mt19937 rng; //used for randomness

public:
    VehicleManager() {
        random_device rd; //used for randomness
        rng.seed(rd()); //used for randomness
    }

    ~VehicleManager() {
        for (Vehicle* v : vehicles) {
            delete v;
        }
        vehicles.clear();
    }

    void addVehicle(Vehicle* v) {
        vehicles.push_back(v);
    }

    void startVehiclesRandomly() {
        uniform_int_distribution<> actionDist(0, 1); //used for randomness
        uniform_real_distribution<> speedDist(10.0, 150.0); //used for randomness

        cout << "--- 1. Randomly Starting Vehicles ---\n";
        for (Vehicle* v : vehicles) {
            if (actionDist(rng) == 1) {
                double s = speedDist(rng);
                v->setSpeed(s);
                cout << v->getType() << " started at " << fixed << setprecision(1) << s << " km/h.\n";
            }
            else {
                v->setSpeed(0);
                cout << v->getType() << " remains stopped.\n";
            }
        }
        cout << "\n";
    }

    void adjustSpeedsRandomly() {
        uniform_real_distribution<> deltaDist(-50.0, 50.0); //used for randomness
        cout << "--- 2. Changing Speeds Randomly ---\n";
        for (Vehicle* v : vehicles) {
            v->changeSpeed(deltaDist(rng));
        }
        cout << "Speeds adjusted.\n\n";
    }

    void displayStatus() const {
        cout << "--- 3. Vehicle Status Report ---\n";
        cout << left << setw(10) << "Type" << " | " << "Status" << "\n";
        cout << "------------------------\n";

        for (const Vehicle* v : vehicles) {
            cout << left << setw(10) << v->getType() << " | ";
            if (v->isStopped()) {
                cout << "STOPPED\n";
            }
            else {
                cout << "Moving at " << fixed << setprecision(2) << v->getSpeed() << " km/h\n";
            }
        }
        cout << "\n";
    }

    void displayAverageSpeed() const {
        cout << "--- 4. Average Speed Calculation ---\n";
        double totalSpeed = 0.0;
        int movingCount = 0;

        for (const Vehicle* v : vehicles) {
            if (!v->isStopped()) {
                totalSpeed += v->getSpeed();
                movingCount++;
            }
        }

        if (movingCount > 0) {
            double average = totalSpeed / movingCount;
            cout << "Moving Vehicles: " << movingCount << "\n";
            cout << "Average Speed:   " << fixed << setprecision(2) << average << " km/h\n";
        }
        else {
            cout << "No vehicles are currently moving.\n";
        }
    }
};

int main() {
    VehicleManager manager;

    manager.addVehicle(new Bike());
    manager.addVehicle(new Car());
    manager.addVehicle(new Plane());
    manager.addVehicle(new Bike());
    manager.addVehicle(new Car());

    manager.startVehiclesRandomly();
    manager.adjustSpeedsRandomly();
    manager.displayStatus();
    manager.displayAverageSpeed();

    return 0;
}