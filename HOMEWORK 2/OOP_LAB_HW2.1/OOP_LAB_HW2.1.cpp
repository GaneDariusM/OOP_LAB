#include <iostream>
#include <string>
#include <exception>
using namespace std;


using AreaCalcFunc = double (*)(double, double);

double AreaCalculator(double length, double width) {
	return length * width;
}

double safeStod(const string& str) {
	if (str.empty()) {
		throw string("Input cannot be empty.");
	}
	try {
		size_t pos = 0;
		double value = stod(str, &pos);

		if (pos != str.length() || value < 0) {
			string message = "Invalid input: \"";
			message += str;
			message += "\" is not a valid non-negative number (or contains trailing characters).";
			throw message;
		}
		return value;
	}
    catch (const exception& e) {
        throw string("Conversion failed due to parsing error for string: \"" + str + "\"");
    }
}

double calculateArea(const string& length_str, const string& width_str = "", AreaCalcFunc calc_func = AreaCalculator) {
	const string& actual_width_str = width_str.empty() ? length_str : width_str;

	double length = safeStod(length_str);
	double width = safeStod(actual_width_str);

	return calc_func(length, width);
}

int main() {
	cout << "--- Rectangle/Square Area Calculator ---\n";
	cout << "Enter the Length (side of square): ";

	string length_input;
	getline(cin, length_input);

    cout << "Enter the Width (optional, press Enter for Square): ";
    string width_input;
    getline(cin, width_input);

    size_t first = width_input.find_first_not_of(" \t\n\r");
    if (string::npos != first) {
        size_t last = width_input.find_last_not_of(" \t\n\r");
        width_input = width_input.substr(first, (last - first + 1));
    }
    else {
        width_input = "";
    }

    try {
        double area = calculateArea(length_input, width_input);

        if (width_input.empty()) {
            cout << "\nShape: Square\n";
            cout << "Side Length: " << length_input << "\n";
        }
        else {
            cout << "\nShape: Rectangle\n";
            cout << "Length: " << length_input << ", Width: " << width_input << "\n";
        }

        cout << "Calculated Area: " << area << "\n";

    }
    catch (const string& e) {
        cerr << "\nERROR: Calculation failed.\n";
        cerr << "Reason: " << e << "\n";
    }
    catch (const exception& e) {
        cerr << "\nERROR: An unexpected error occurred.\n";
        cerr << "Reason: " << e.what() << "\n";
    }

    return 0;
}