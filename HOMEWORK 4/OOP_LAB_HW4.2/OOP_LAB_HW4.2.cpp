#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Address {
private:
    string city;
    string street;
    int number;

public:
    Address(string city="", string street="", int number = 0) {
        this->city = city;
        this->street = street;
        this->number = number;
    }

    void showAddress() const {
        cout << street << " " << number << ", " << city << endl;
    }
};

class Engine {
protected:
    string type;
    int horsepower;

public:
    Engine(string type="", int horsepower = 0) {
        this->type = type;  
        this->horsepower = horsepower;
    }

    void start() {
        cout << "Engine started (" << type << ", " << horsepower << " HP)" << endl;
    }

    void stop() {
        cout << "Engine stopped." << endl;
    }
};

class Vehicle {
protected:
    string plateNumber;
    Engine engine;

public:
    Vehicle(string plateNumber, Engine engine){
        this->plateNumber = plateNumber;
        this->engine = engine;
    }

    string getPlateNumber() const {
        return plateNumber;
    }

    virtual void move() {
        engine.start();
        cout << "Vehicle with plate " << plateNumber << " is moving." << endl;
    }

    virtual void stop() {
        engine.stop();
        cout << "Vehicle stopped." << endl;
    }
};

class Car : public Vehicle {
private:
    string brand;
    int seats;

public:
    Car(string plateNumber, Engine engine, string brand, int seats)
        : Vehicle(plateNumber, engine) {
        this->brand = brand;
        this->seats = seats;
    }

    void move() override {
        cout << "Car " << brand << " (" << plateNumber << ") is driving." << endl;
    }
};

class Bus : public Vehicle {
private:
    int capacity;
    string route;

public:
    Bus(string plateNumber, Engine engine, int capacity, string route)
        : Vehicle(plateNumber, engine) {
        this->capacity = capacity;
        this->route = route;
    }

    void move() override {
        cout << "Bus on route " << route << " with capacity " << capacity << " is departing." << endl;
    }

    int getCapacity() const { 
        return capacity; 
    }
};

class Person {
protected:
    string name;
    int age;

public:
    Person(string name, int age){
        this->name = name;
        this->age = age;
    }

    virtual void displayInfo() const {
        cout << "Name: " << name << ", Age: " << age << endl;
    }
};

class Driver : public Person {
private:
    string licenseNumber;
    int experienceYears;

public:
    Driver(string name, int age, string licenseNumber, int experienceYears)
        : Person(name, age) {
        this->licenseNumber = licenseNumber;
        this->experienceYears = experienceYears;
    }

    void drive(Vehicle& v) {
        cout << name << " starts driving vehicle with plate " << v.getPlateNumber() <<endl;
        v.move();
    }
};

class Commuter : public Person {
private:
    int ticketID;

public:
    Commuter(string name, int age, int ticketID)
        : Person(name, age) {
        this->ticketID = ticketID;
    }

    void boardBus(Bus& bus) {
        cout << name << " boards the bus on route " << bus.getCapacity() << "." << endl;
    }
};

class Mosquito {
private:
    string species;
    bool isInsideBus;

public:
    Mosquito(string species = "Culex") {
        this->species = species;
        this->isInsideBus = false;
    }

    void enterBus() {
        isInsideBus = true;
        cout << "A " << species << " mosquito entered the bus!" << endl;
    }

    void leaveBus() {
        isInsideBus = false;
        cout << "The mosquito left the bus." << endl;
    }
};

class BusStation {
private:
    string name;
    Address address;
    vector<Bus> buses;

public:
    BusStation(string name, Address address) {
        this->name = name;
        this->address = address;
    }

    void addBus(const Bus& bus) {
        buses.push_back(bus);
    }

    void showBuses() const {
        cout << "Buses at " << name << " station:" << endl;
        for (const auto& b : buses) {
            cout << " - Bus with capacity: " << b.getCapacity() << endl;
        }
    }
};

int main() {
    Engine diesel("Diesel", 250);
    Bus bus1("B-123-XYZ", diesel, 50, "Downtown");

    Address addr("Bucharest", "Main Street", 12);
    BusStation station("Central Station", addr);

    Driver d("Ion Popescu", 45, "RO123456", 20);
    Commuter c("Ana", 25, 1001);
    Mosquito m;

    station.addBus(bus1);
    station.showBuses();

    d.drive(bus1);
    c.boardBus(bus1);
    m.enterBus();

    bus1.stop();
    m.leaveBus();

    return 0;
}
