#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Student {
private:
	int id;
	string name;

public:
	Student(const int& id, const string& name) {
		this->id = id;
		this->name = name;
	}

	int getId() const {
		return id;
	}

	const string& getName() const {
		return name;
	}

	void display() const {
		cout << "| " << id << " | " << name << endl;
	}
};
class StudentHelper {
public:
	static const Student* searchStudent(const vector<Student*>& studentList, int targetID) {
		cout << "Searching for student id " << targetID << "..." << endl;
		auto is_found = [targetID](const Student& s) -> bool {
			return s.getId() == targetID;
			};
		
		for (const auto& student : studentList) {
			if (is_found(*student))
				return student;
		}
		return nullptr;
	}
	
};

int main() {
	vector<Student*> studentList = {
		new Student(101, "Maria"),
		new Student(105, "Dan"),
		new Student(112, "Paul"),
		new Student(120, "Cristina"),
		new Student(104, "Tudor")
	};

	cout << "--- Current Student List ---\n";
	for (const auto& s : studentList)
		s->display();
	cout << "-----------------------------" << endl;

	if (StudentHelper::searchStudent(studentList, 112))
		cout << "Student found!" << endl;
	else
		cout << "Student not found" << endl;
	if (StudentHelper::searchStudent(studentList, 106))
		cout << "Student found!" << endl;
	else
		cout << "Student not found!" << endl;

	return 0;
}