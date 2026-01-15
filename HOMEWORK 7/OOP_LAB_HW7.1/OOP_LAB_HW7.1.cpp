#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Group {
public:
    class Student {
    private:
        string name;
        int ID;
        double grade;

    public:
        Student(string name, int ID, double grade) {
            this->name = name;
            this->ID = ID;
            this->grade = grade;
        }

        void printDetails() const {
            cout << "   - ID: " << ID
                << " | Name: " << name
                << " | GRADE: " << grade << endl;
        }
    };

private:
    string facultyName;
    int groupNumber;

    // 1) Where to put the list?
    // we put the list inside the Group class as a private member.
    // because the Group manages its own students.
    vector<Student> studentList;

public:
    Group(string facultyName, int groupNumber) {
        this->facultyName = facultyName;
        this->groupNumber = groupNumber;
    }

    void addStudent(string name, int id, double grade) {
        studentList.push_back({ name, id, grade });
    }

    void displayGroupInfo() const {
        cout << "========================================" << endl;
        cout << "FACULTY: " << facultyName << endl;
        cout << "GROUP:   " << groupNumber << endl;
        cout << "----------------------------------------" << endl;

        if (studentList.empty()) {
            cout << "   (No students in this group yet)" << endl;
        }
        else {
            for (const auto& student : studentList) {
                student.printDetails();
            }
        }
        cout << "========================================" << endl << endl;
    }
};

int main() {
    vector<Group> universityGroups;

    Group csGroup("Computer Science", 1);
    csGroup.addStudent("Popescu Andrei", 2023001, 9.3);
    csGroup.addStudent("Cristian Paul", 2023002, 3.5);
    universityGroups.push_back(csGroup);

    Group mechGroup("Mechanical Engineering", 4);
    mechGroup.addStudent("Tudor Marian", 2023005, 8.2);
    mechGroup.addStudent("Anghel Stefan", 2023006, 5.9);
    mechGroup.addStudent("Catalin Ion", 2023007, 7.8);
    universityGroups.push_back(mechGroup);

    Group elecGroup("Electrical Engineering", 2);
    universityGroups.push_back(elecGroup);

    cout << "--- University Groups Info ---" << endl;
    for (const auto& grp : universityGroups) {
        grp.displayGroupInfo();
    }

    return 0;
}