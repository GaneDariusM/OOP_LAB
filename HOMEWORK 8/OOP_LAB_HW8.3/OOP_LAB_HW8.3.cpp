#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

class Student {
private:
    int key; 
    string name;

public:
    Student(int key, string name){
        this->key = key;
        this->name = name;
    }

    int getKey() const {
        return key;
    }

    void print() const {
        cout << "{ID: " << key << ", Name: " << name << "}";
    }
};

template <typename T>
class ListManager {
private:
    vector<T> elements;

public:
    void add(const T& item) {
        elements.push_back(item);
    }

    template <typename K>
    int findIndexByKey(const K& searchKey) const {
        for (size_t i = 0; i < elements.size(); ++i) {
            if (elements[i].getKey() == searchKey) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    void removeByIndex(int index) {
        if (index < 0 || index >= static_cast<int>(elements.size())) {
            cout << "Error: Index " << index << " out of bounds.\n";
            return;
        }
        elements.erase(elements.begin() + index);
        cout << "Index " << index << " removed.\n";
    }

    void displayKeys() const {
        cout << "Keys: [ ";
        for (const auto& item : elements) {
            cout << item.getKey() << " ";
        }
        cout << "]\n";
    }

    void sortList(bool ascending = true) {
        if (ascending) {
            sort(elements.begin(), elements.end(), [](const T& a, const T& b) {
                return a.getKey() < b.getKey();
                });
        }
        else {
            sort(elements.begin(), elements.end(), [](const T& a, const T& b) {
                return a.getKey() > b.getKey();
                });
        }
        cout << "List sorted " << (ascending ? "Ascending" : "Descending") << ".\n";
    }
};

int main() {
    ListManager<Student> manager;

    manager.add(Student(20, "Maria"));
    manager.add(Student(5, "George"));
    manager.add(Student(15, "Tudor"));

    cout << "--- Initial ---\n";
    manager.displayKeys();

    int index = manager.findIndexByKey(5);
    if (index != -1)
        cout << "Key 5 found at index: " << index << '\n';
    else
        cout << "Key 5 not found.\n";

    cout << "\n--- Sorting ---\n";
    manager.sortList(true); //true = ascending, false = descending
    manager.displayKeys();

    cout << "\n--- Removing Index 0 ---" << endl;
    manager.removeByIndex(0);
    manager.displayKeys();

    return 0;
}