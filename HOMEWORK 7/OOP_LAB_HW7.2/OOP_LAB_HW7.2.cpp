#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
using namespace std;

class FleetManager {
public:
    class Driver;

    class Car {
    private:
        string model;
        string plate;

        Driver* assignedDriver;

        friend class FleetManager; // Allow FleetManager to access private members (specifically assignedDriver)

    public:
        Car(string model, string plate) {
            this->model = model;
            this->plate = plate;
            this->assignedDriver = nullptr;
        }

        string getInfo() const { 
            return model + " (" + plate + ")"; 
        }
    };

    class Driver {
    private:
        string name;

        Car* assignedCar;

        friend class FleetManager;

    public:
        Driver(string name) {
            this->name = name;
            this->assignedCar = nullptr;
        }

        string getName() const { 
            return name; 
        }
    };

private:
    vector<Car*> fleetList;

public:
    ~FleetManager() {
        for (auto car : fleetList) {
            delete car->assignedDriver;
            delete car;
        }
        fleetList.clear();
    }

    void addPair(string carModel, string plate, string driverName) {
        Car* newCar = new Car(carModel, plate);
        Driver* newDriver = new Driver(driverName);

        newCar->assignedDriver = newDriver;
        newDriver->assignedCar = newCar;

        fleetList.push_back(newCar);
    }

    void removeByPlate(string plate) {
        auto it = remove_if(fleetList.begin(), fleetList.end(),
            [&plate](Car* c) {
                if (c->plate == plate) {
                    delete c->assignedDriver;
                    delete c;
                    return true;
                }
                return false;
            });

        if (it != fleetList.end()) {
            fleetList.erase(it, fleetList.end());
            cout << "[Manager] Removed car " << plate << " and its driver." << endl;
        }
    }

    void displayFleet() const {
        cout << "=== FLEET REPORT ===" << endl;
        if (fleetList.empty()) {
            cout << "Fleet is empty." << endl;
            return;
        }

        for (const auto& car : fleetList) {
            cout << "Car: " << car->getInfo();
            if (car->assignedDriver) {
                cout << " | Driven by: " << car->assignedDriver->getName();
            }
            cout << endl;
        }
        cout << "Total Units: " << fleetList.size() << "\n" << endl;
    }
};

int main() {
    FleetManager fm;

    fm.addPair("BMW X5", "B-101-ALX", "Popa Alex");
    fm.addPair("Audi A4", "CJ-99-MAR", "Ionescu Maria");
    fm.addPair("Dacia Spring", "DJ-10-ANG", "Anghel Stefan");

    fm.displayFleet();

    fm.removeByPlate("B-101-ALX");
    cout << endl;

    fm.displayFleet();

    /*
    4. Investigate and argue how flexible are these data structure
    
    This approach is highly flexible for logic but rigid for safety.
    - The 1:1 rule is impossible to break from main(). You cannot access the pointers to mess them up.
      The user cannot manually link Cars and Drivers. They must use the Manager, ensuring the 1:1 rule is never broken.

    - Because we use pointers and the Manager has full access, implementing complex
      operations like "Swap Drivers", "Replace Car" or "Trade Fleets" is very easy
      for the Manager to do internally, as it just involves moving pointers around.
    */


    return 0;
}