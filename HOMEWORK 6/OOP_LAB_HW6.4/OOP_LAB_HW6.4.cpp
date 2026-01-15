#include <iostream>
using namespace std;

class Time {
private:
    int year, month, day, hour, min, sec;

    void normalize() {
        if (sec >= 60) {
            min += sec / 60;
            sec = sec % 60;
        }

        if (min >= 60) {
            hour += min / 60;
            min = min % 60;
        }

        if (hour >= 24) {
            day += hour / 24;
            hour = hour % 24;
        }

        if (day > 30) {
            month += day / 30;
            day = day % 30;
            if (day == 0) 
                day = 1; // days start at 1, not 0
        }

        if (month > 12) {
            year += month / 12;
            month = month % 12;
            if (month == 0) month = 1;
        }
    }

public:
    Time(int year = 0, int month = 0, int day = 0, int hour = 0, int min = 0, int sec = 0) {
        this->year = year;
        this->month = month;
        this->day = day;
        this->hour = hour;
        this->min = min;
        this->sec = sec;
    }



    Time operator+(const Time& other) {
        Time result;
        result.sec = this->sec + other.sec;
        result.min = this->min + other.min;
        result.hour = this->hour + other.hour;
        result.day = this->day + other.day;
        result.month = this->month + other.month;
        result.year = this->year + other.year;

        result.normalize();
        return result;
    }

    Time operator-(const Time& other) {
        Time result = *this; 

        result.sec -= other.sec;
        if (result.sec < 0) {
            result.sec += 60; // Borrow from minute
            result.min--;
        }

        result.min -= other.min;
        if (result.min < 0) {
            result.min += 60; // Borrow from hour
            result.hour--;
        }

        result.hour -= other.hour;
        if (result.hour < 0) {
            result.hour += 24; // Borrow from day
            result.day--;
        }

        result.day -= other.day;
        // Further borrowing for months/years omitted for simplicity

        return result;
    }

    bool operator==(const Time& other) {
        return (year == other.year && month == other.month && day == other.day &&
            hour == other.hour && min == other.min && sec == other.sec);
    }

    bool operator!=(const Time& other) {
        return !(*this == other);
    }

    void print() {
        cout << year << "-" << month << "-" << day << " " << hour << ":" << min << ":" << sec << endl;
    }
};

int main() {
    Time t1(2025, 5, 1, 10, 30, 50); //2025-5-1 10:30:50
    Time t2(0, 0, 0, 2, 40, 20);    // -------- 02:40:20

    cout << "Time 1: "; 
    t1.print();
    cout << "Time 2: "; 
    t2.print();
    cout << "-----------------------" << endl;

    // 1. Test Sum (+)
    // 50s + 20s = 70s -> 1m 10s
    // 30m + 40m + 1m(carry) = 71m -> 1h 11m
    // 10h + 2h + 1h(carry) = 13h
    Time sum = t1 + t2;
    cout << "Sum (+):   "; 
    sum.print();

    // 2. Test Subtraction (-)
    Time diff = t1 - t2;
    cout << "Diff (-):  "; 
    diff.print();

    // 3. Test Comparison (==)
    if (t1 == t2) 
        cout << "t1 is equal to t2" << endl;
    else 
        cout << "t1 is NOT equal to t2" << endl;
    
    cout << endl;
    
    // 4. Test Comparison (!=)
    if (t2 != t1)
        cout << "t2 is NOT equal to t1" << endl;
    else
        cout << "t2 is equal to t1" << endl;

    return 0;
}