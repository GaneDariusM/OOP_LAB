#include <iostream>
#include <string>

#define DEBUG

#ifdef DEBUG
void debug_message(const std::string& message) {
	std::cerr << "(DEBUG) " << message << '\n';
}
#else
void debug_message(const std::string& message) {
	//Do nothing
}
#endif


int main()
{
	std::cout << "Application started.\n";
	debug_message("Checking user input data...");
	int n = 12;
	if (n > 10) {
		debug_message("Data check validated. Value: " + std::to_string(n));
	}
	else {
		debug_message("Data check failed. Value too low.");
	}
	std::cout << "Application finished.\n";
	return 0;
}
