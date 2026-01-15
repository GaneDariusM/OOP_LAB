#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
using namespace std;

struct Person {
	string name;
	int age;

	void print() const{
		cout << name << "(" << age << ")" << endl;
	}
};

vector<Person> personList = {
	{"Ana", 18},
	{"Cristi", 21},
	{"Marius", 30},
	{"Paul", 5},
	{"Denis", 18}
};

void printList(const string& title, const vector<Person>& personList) {
	cout << "\n--- " << title << " ---" << endl;
	for (const auto& p: personList) {
		if (p.age < 0)
			throw 1; //invalid age
		else
			p.print();
	}
}

auto compareByAgeDesc = [](const Person& p1, const Person& p2) -> bool {
	return p1.age > p2.age;
	};

void sortByAgeDesc() {
	vector<Person> list_copy = personList;
	sort(list_copy.begin(), list_copy.end(), compareByAgeDesc);
	printList("LIST SORTED BY AGE(DESCENDING)", list_copy);
}

auto compareByNameAsc = [](const Person& p1, const Person& p2) -> bool {
	return p1.name < p2.name;
	};

void sortByNameAsc() {
	vector<Person> list_copy = personList;
	sort(list_copy.begin(), list_copy.end(), compareByNameAsc);
	printList("LIST SORTED BY NAME (ASCENDING)", list_copy);
}
int main() {
	try {
		printList("ORIGINAL LIST", personList);
		sortByAgeDesc();
		sortByNameAsc();
	}
	catch (const int& e) {
		if (e == 1)
			cerr << "ERROR: AGE CANNOT BE NEGATIVE" << endl;
	}
	catch (...) {
		cerr << "ERROR: UNEXPECTED ERROR OCCURED" << endl;
	}
	return 0;
}