#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>
#include <iomanip>
#include <format>

using namespace std;

class Date {
private:
    int day, month, year;

    static bool isLeapYear(int y);
    static int daysInMonth(int m, int y);
    static bool isValid(int d, int m, int y);

public:
    Date();
    Date(int d, int m, int y);
    Date(const Date& other) = default;
    Date& operator=(const Date& o) = default;

    int getDay()   const;
    int getMonth() const;
    int getYear()  const;

    void setDay(int d);
    void setMonth(int m);
    void setYear(int y);

    bool operator==(const Date& o) const;
    bool operator< (const Date& o) const;
    bool operator<=(const Date& o) const;
    bool operator> (const Date& o) const;

    friend ostream& operator<<(ostream& os, const Date& d);
    friend istream& operator>>(istream& is, Date& d);

    string toString() const;
    static Date fromString(const string& s);
};

