#include <iostream>
#include <vector>
#include <string>
using namespace std;


class Person {
private:
    string name;
    int age;

public:
    Person(string name, int age){
        this->name = name;
        this->age = age;
    }
    int getAge() const { 
        return age; 
    }
    string getName() const { 
        return name; 
    }
};

class Car {
private:
    string model;
    int age;

public:
    Car(string model, int age){
        this->model = model;
        this->age = age;
    }
    int getAge() const { 
        return age; 
    }
    string getModel() const { 
        return model; 
    }
};

class ListHelper {
public:
    static void initPeople(vector<Person>& list) {
        list.emplace_back("Marius", 30);
        list.emplace_back("Bogdan", 45);
        list.emplace_back("Cristi", 22);
        list.emplace_back("Diana", 60);
    }

    static void initCars(vector<Car>& list) {
        list.clear();
        list.emplace_back("Toyota Corolla", 5);
        list.emplace_back("Ford Focus", 12);
        list.emplace_back("Honda Civic", 2);
    }

    template <typename T>
    static double calculateAverage(const vector<T>& list) {
        if (list.empty()) 
            return 0.0;

        double sum = 0;
        for (const auto& item : list) {
            sum += item.getAge();
        }
        return sum / list.size();
    }
};

int main() {
    vector<Person> people;
    vector<Car> cars;

    ListHelper::initPeople(people);
    ListHelper::initCars(cars);

    cout << "--- Calculating Averages ---\n";

    double avgPerson = ListHelper::calculateAverage(people);
    double avgCar = ListHelper::calculateAverage(cars);

    cout << "Average Person Age: " << avgPerson << " years\n";
    cout << "Average Car Age:    " << avgCar << " years\n";

    return 0;
}