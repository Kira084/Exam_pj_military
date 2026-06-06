#include "Soldier.h"


int Soldier::totalCount = 0;

Soldier::Soldier()
    : lastName(""), company(""), rank(""),
    birthDate(), serviceDate(), unit("") {
    totalCount++;
}

Soldier::Soldier(const string& lastName, const string& company, const string& rank,
    const Date& birthDate, const Date& serviceDate, const string& unit)
    : lastName(lastName), company(company), rank(rank),
    birthDate(birthDate), serviceDate(serviceDate), unit(unit) {
    totalCount++;
}

Soldier::Soldier(const Soldier& other)
    : lastName(other.lastName), company(other.company), rank(other.rank),
    birthDate(other.birthDate), serviceDate(other.serviceDate), unit(other.unit) {
    totalCount++;
}

Soldier::~Soldier() {
    totalCount--;
}

string Soldier::getLastName() const { return lastName; }
string Soldier::getCompany() const { return company; }
string Soldier::getRank()const { return rank; }
Date   Soldier::getBirthDate()const { return birthDate; }
Date   Soldier::getServiceDate() const { return serviceDate; }
string Soldier::getUnit() const { return unit; }

void Soldier::setLastName(const string& v) { if (v.empty()) throw invalid_argument("Last name cannot be empty"); lastName = v; }
void Soldier::setCompany(const string& v) { if (v.empty()) throw invalid_argument("Company cannot be empty");   company = v; }
void Soldier::setRank(const string& v) { if (v.empty()) throw invalid_argument("Rank cannot be empty");      rank = v; }
void Soldier::setBirthDate(const Date& v) { birthDate = v; }
void Soldier::setServiceDate(const Date& v) { serviceDate = v; }
void Soldier::setUnit(const string& v) { if (v.empty()) throw invalid_argument("Unit cannot be empty");      unit = v; }

int Soldier::getTotalCount() { return totalCount; }

bool Soldier::operator==(const Soldier& o) const { return lastName == o.lastName; }
bool Soldier::operator< (const Soldier& o) const { return lastName < o.lastName; }

ostream& operator<<(ostream& os, const Soldier& s) {
    os << format("  Last name   : {}\n", s.lastName)
        << format("  Company     : {}\n", s.company)
        << format("  Rank        : {}\n", s.rank)
        << format("  Birth date  : {}\n", s.birthDate.toString())
        << format("  Service date: {}\n", s.serviceDate.toString())
        << format("  Unit        : {}\n", s.unit);
    return os;
}
