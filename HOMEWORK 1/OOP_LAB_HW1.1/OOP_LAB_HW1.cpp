#include <iostream>
#include <iomanip>
using namespace std;

class TemperatureConverter {
public:
	double celsiusToFahrenheit(double celsius) {
		//F= C * (9/5) + 32
		return (celsius * 9.0 / 5.0) + 32.0;
	}
	double fahrenheitToCelsius(double fahrenheit) {
		//C= (F - 32) * (5/9)
		return (fahrenheit - 32.0) * 5.0 / 9.0;
	}
};


int main(){
	TemperatureConverter converter;
	cout << fixed <<setprecision(2); //Always output numbers with 2 decimals
	cout << "------- TEMPERATURE CONVERTER -------\n";
	
	//Celsius to Fahrenheit
	
	double tempCelsius;
	cout << "Read Celsius temperature: ";
	cin >> tempCelsius;
	double tempFahrenheit = converter.celsiusToFahrenheit(tempCelsius);
	cout << "Converted Celsius->Fahrenheit: " << tempFahrenheit << '\n';

	//Fahrenheit to Celsius

	double tempFahrenheit2;
	cout << "Read Fahrenheit temperature: ";
	cin >> tempFahrenheit2;
	double tempCelsius2 = converter.fahrenheitToCelsius(tempFahrenheit2);
	cout << "Converted Fahrenheit->Celsius: " << tempCelsius2 << '\n';
	cout << "------------------------------------";

	return  0;
}
