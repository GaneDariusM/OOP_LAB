#include <iostream>
using namespace std;

void hello() {
#if defined(_WIN32) || defined(_WIN64)
	cout << "Hello Windows!\n";
#elif defined(__linux__)
	cout << "Hello Linux!\n";
#else
	cout << "Hello Unknown OS!\n";
#endif	
}

int main()
{
	cout << "System check...\n";
	hello();
	return 0;
}