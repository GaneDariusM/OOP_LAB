#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

class Student {
private:
	string name;
	int grade;

public:
	Student(const string& name, const int& grade) {
		this->name = name;
		this->grade = grade;
	}

	const string& getName() const {
		return name;
	}

	int getGrade() const {
		return grade;
	}

	void display() const {
		cout << "| " << setw(10) << name << " | " << setw(5) << grade << endl;
	}
};
class StudentHelper {
public:
	static const int maxGrade(const vector<Student*>& studentList) {
		int max1 = -1;
		for (const auto& student : studentList) {
			if (student->getGrade() > max1)
				max1 = student->getGrade();
		}
		return max1;
	}

	static const Student* bestStudents(const vector<Student*>& studentList, const int maxGrade) {
		for (const auto& student : studentList) {
			if (student->getGrade() == maxGrade)
				cout << student->getName() << endl;
		}
		return nullptr;
	}
};

int main() {
	vector<Student*> studentList = {
		new Student("Maria", 8),
		new Student("Dan", 5),
		new Student("Paul", 7),
		new Student("Cristina", 6),
		new Student("Tudor", 8)
	};

	cout << "--- Current Student List ---\n";
	for (const auto& s : studentList)
		s->display();
	cout << "-----------------------------" << endl;
	
	int maxGrade = StudentHelper::maxGrade(studentList);
	cout << "Highest grade obtained is: " << maxGrade << endl;
	cout << "--- Students who obtained the highest grade ---" << endl;
	StudentHelper::bestStudents(studentList, maxGrade);
	return 0;
}