#include "Awarded.h"
#include <sstream>

Awarded::Awarded()
    : Soldier(), awardName(""), prize(0.0), bonus(0.0) {
}

Awarded::Awarded(const string& lastName, const string& company, const string& rank,
    const Date& birthDate, const Date& serviceDate, const string& unit,
    const string& awardName, double prize, double bonus)
    : Soldier(lastName, company, rank, birthDate, serviceDate, unit),
    awardName(awardName), prize(prize), bonus(bonus) {
}

Awarded::Awarded(const Awarded& other)
    : Soldier(other), awardName(other.awardName), prize(other.prize), bonus(other.bonus) {
}

Awarded::~Awarded() {}

string Awarded::getAwardName() const { return awardName; }
double Awarded::getPrize() const { return prize; }
double Awarded::getBonus() const { return bonus; }

void Awarded::setAwardName(const string& v) { if (v.empty()) throw invalid_argument("Award name cannot be empty"); awardName = v; }
void Awarded::setPrize(double v) { if (v < 0)  throw invalid_argument("Prize cannot be negative");   prize = v; }
void Awarded::setBonus(double v) { if (v < 0)    throw invalid_argument("Bonus cannot be negative");   bonus = v; }

bool Awarded::operator==(const Awarded& o) const {
    return getLastName() == o.getLastName() && awardName == o.awardName;
}

void Awarded::print() const {
    cout << format("  [Awarded]\n");
    cout << *static_cast<const Soldier*>(this);
    cout << format("  Award name : {}\n", awardName)
        << format("  Prize      : {:.2f}\n", prize)
        << format("  Bonus      : {:.2f}\n", bonus);
}

void Awarded::inputData() {
    string ln, comp, rnk, unt, award;
    double prz, bon;
    Date bd, sd;

    cout << "Last name: ";   
    getline(cin, ln);
    cout << "Company: ";      
    getline(cin, comp);
    cout << "Rank: ";        
    getline(cin, rnk);
    cout << "Birth date (DD/MM/YYYY): ";   cin >> bd; cin.ignore();
    cout << "Service date (DD/MM/YYYY): "; cin >> sd; cin.ignore();
    cout << "Unit: ";        
    getline(cin, unt);
    cout << "Award name: ";  
    getline(cin, award);
    cout << "Prize: ";        cin >> prz; cin.ignore();
    cout << "Bonus: ";        cin >> bon; cin.ignore();

    setLastName(ln); setCompany(comp); setRank(rnk);
    setBirthDate(bd); setServiceDate(sd); setUnit(unt);
    setAwardName(award); setPrize(prz); setBonus(bon);
}

string Awarded::getType() const { return "Awarded"; }

string Awarded::toFileLine() const {
    return format("Awarded|{}|{}|{}|{}|{}|{}|{}|{:.2f}|{:.2f}",
        getLastName(), getCompany(), getRank(),
        getBirthDate().toString(), getServiceDate().toString(), getUnit(),
        awardName, prize, bonus);
}

Awarded Awarded::fromFileLine(const string& line) {
    istringstream ss(line);
    string token[10];
    for (int i = 0; i < 10; i++) getline(ss, token[i], '|');
    return Awarded(token[0], token[1], token[2],
        Date::fromString(token[3]), Date::fromString(token[4]), token[5],
        token[6], stod(token[7]), stod(token[8]));
}
