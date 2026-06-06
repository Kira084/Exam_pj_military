#include "Date.h"

bool Date::isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int Date::daysInMonth(int m, int y) {
    static const int days[] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };
    if (m == 2 && Date::isLeapYear(y)) return 29;
    return days[m];
}

bool Date::isValid(int d, int m, int y) {
    if (y < 1 || m < 1 || m > 12) return false;
    return d >= 1 && d <= Date::daysInMonth(m, y);
}

Date::Date() : day(1), month(1), year(2000) {}

Date::Date(int d, int m, int y) {
    if (!Date::isValid(d, m, y))
        throw invalid_argument(format("Invalid date: {}/{}/{}", d, m, y));
    day = d; month = m; year = y;
}

int Date::getDay()   const { return day; }
int Date::getMonth() const { return month; }
int Date::getYear()  const { return year; }

void Date::setDay(int d) {
    if (!Date::isValid(d, month, year)) throw invalid_argument("Invalid day");
    day = d;
}
void Date::setMonth(int m) {
    if (!Date::isValid(day, m, year)) throw invalid_argument("Invalid month");
    month = m;
}
void Date::setYear(int y) {
    if (!Date::isValid(day, month, y)) throw invalid_argument("Invalid year");
    year = y;
}

bool Date::operator==(const Date& o) const { return day == o.day && month == o.month && year == o.year; }
bool Date::operator< (const Date& o) const {
    if (year != o.year)  return year < o.year;
    if (month != o.month) return month < o.month;
    return day < o.day;
}
bool Date::operator<=(const Date& o) const { return *this < o || *this == o; }
bool Date::operator> (const Date& o) const { return o < *this; }

ostream& operator<<(ostream& os, const Date& d) {
    os << format("{:02}/{:02}/{:04}", d.day, d.month, d.year);
    return os;
}

istream& operator>>(istream& is, Date& d) {
    char sep;
    int dd, mm, yy;
    is >> dd >> sep >> mm >> sep >> yy;
    if (!Date::isValid(dd, mm, yy)) throw invalid_argument("Invalid date input");
    d.day = dd; d.month = mm; d.year = yy;
    return is;
}

string Date::toString() const {
    return format("{:02}/{:02}/{:04}", day, month, year);
}

Date Date::fromString(const string& s) {
    int d, m, y; char sep;
    istringstream iss(s);
    iss >> d >> sep >> m >> sep >> y;
    return Date(d, m, y);
}
