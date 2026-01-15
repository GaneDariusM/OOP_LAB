#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

class User {
private:
    string username;
    string password;
    double balance;

public:
    User(const string& username, const string& password, double balance){
        this->username = username;
        this->password = password;
        this->balance = balance;
    }

    const string& getUsername() const {
        return username;
    }

    double getBalance() const {
        return balance;
    }

    bool checkPassword(const string& pass) const {
        return pass == password;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposit successful. New balance: $" << fixed << setprecision(2) << balance << endl;
        }
        else {
            cout << "Error: Deposit amount must be positive." << endl;
        }
    }

    bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "Error: Withdrawal amount must be positive." << endl;
            return false;
        }
        if (amount > balance) {
            cout << "Error: Insufficient funds. Cannot withdraw $" << amount << endl;
            return false;
        }

        balance -= amount;
        cout << "Withdrawal successful. New balance: $" << fixed << setprecision(2) << balance << endl;
        return true;
    }
};


class BankApp {
private:
    static vector<User*> allUsers;
    User* activeUser;

    bool isUserLoggedIn() const {
        if (activeUser == nullptr) {
            cout << "Access Denied: You must be logged in to perform this operation." << endl;
            return false;
        }
        return true;
    }

public:
    BankApp() : activeUser(nullptr) {}
    static void initializeBankData() {
        allUsers.push_back(new User("admin", "pass123", 1000.50));
        allUsers.push_back(new User("gdm", "hello", 150.00));
        allUsers.push_back(new User("vmaria", "secure", 2500.75));
    }

    static int getUserCount() {
        return allUsers.size();
    }

    void login(const string& username, const string& password) {
        if (activeUser != nullptr) {
            cout << "Error: Already logged in as " << activeUser->getUsername() << ". Please log out first." << endl;
            return;
        }

        for (User* user : allUsers) {
            if (user->getUsername() == username && user->checkPassword(password)) {
                activeUser = user;
                cout << "Login successful. Welcome, " << activeUser->getUsername() << "!" << endl;
                return;
            }
        }

        cout << "Login failed: Invalid username or password." << endl;
    }

    void logout() {
        if (isUserLoggedIn()) {
            cout << "Goodbye, " << activeUser->getUsername() << ". You have been logged out." << endl;
            activeUser = nullptr;
        }
        else {
            cout << "Error: No user is currently logged in." << endl;
        }
    }

    void deposit(double amount) {
        if (isUserLoggedIn()) {
            activeUser->deposit(amount);
        }
    }

    void withdraw(double amount) {
        if (isUserLoggedIn()) {
            activeUser->withdraw(amount);
        }
    }

    void displayBalance() const {
        if (isUserLoggedIn()) {
            cout << "User: " << activeUser->getUsername() << endl;
            cout << "Current Balance: $" << fixed << setprecision(2) << activeUser->getBalance() << endl;
        }
    }
};

vector<User*> BankApp::allUsers;

int main() {
    BankApp::initializeBankData();

    cout << "--- Welcome to the Bank App ---" << endl;
    cout << "Total users in the system: " << BankApp::getUserCount() << endl;

    BankApp* myApp = new BankApp();

    cout << "\n--- Test 1: Operations while logged out ---\n";
    myApp->displayBalance();
    myApp->deposit(100.0);

    cout << "\n--- Test 2: Bad login attempt ---\n";
    myApp->login("admin", "wrongpassword");

    cout << "\n--- Test 3: Correct login ---\n";
    myApp->login("gdm", "hello");

    cout << "\n--- Test 4: Operations while logged in ---\n";
    myApp->displayBalance();
    myApp->deposit(50.25);
    myApp->withdraw(2000.00);
    myApp->withdraw(75.00);
    myApp->displayBalance();

    cout << "\n--- Test 5: Logging out ---\n";
    myApp->logout();

    cout << "\n--- Test 6: Operations after logout ---\n";
    myApp->displayBalance();

    return 0;
}