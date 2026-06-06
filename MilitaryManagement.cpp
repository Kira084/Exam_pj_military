#include "MilitaryManagement.h"
#include <sstream>

MilitaryManagement::MilitaryManagement()
    : Soldier(), districtName(""), position(""), yearsOfService(0), bonus(0.0) {
}

MilitaryManagement::MilitaryManagement(const string& lastName, const string& company, const string& rank,
    const Date& birthDate, const Date& serviceDate, const string& unit,
    const string& districtName, const string& position,
    int yearsOfService, double bonus)
    : Soldier(lastName, company, rank, birthDate, serviceDate, unit),
    districtName(districtName), position(position),
    yearsOfService(yearsOfService), bonus(bonus) {
}





MilitaryManagement::MilitaryManagement(const MilitaryManagement& other)
    : Soldier(other), districtName(other.districtName), position(other.position),
    yearsOfService(other.yearsOfService), bonus(other.bonus) {
}

MilitaryManagement::~MilitaryManagement() {}

string MilitaryManagement::getDistrictName() const { return districtName; }
string MilitaryManagement::getPosition() const { return position; }
int    MilitaryManagement::getYearsOfService() const { return yearsOfService; }
double MilitaryManagement::getBonus() const { return bonus; }

void MilitaryManagement::setDistrictName(const string& v) { if (v.empty()) throw invalid_argument("District name cannot be empty"); districtName = v; }
void MilitaryManagement::setPosition(const string& v) { if (v.empty()) throw invalid_argument("Position cannot be empty"); position = v; }
void MilitaryManagement::setYearsOfService(int v) { if (v < 0)  throw invalid_argument("Years cannot be negative");   yearsOfService = v; }
void MilitaryManagement::setBonus(double v) { if (v < 0) throw invalid_argument("Bonus cannot be negative");     bonus = v; }

bool MilitaryManagement::operator==(const MilitaryManagement& o) const {
    return getLastName() == o.getLastName() && position == o.position;
}

void MilitaryManagement::print() const {
    cout << format("  [Management]\n");
    cout << *static_cast<const Soldier*>(this);
    cout << format("  District     : {}\n", districtName)

        << format("  Position     : {}\n", position)
        << format("  Years served : {}\n", yearsOfService)
        << format("  Bonus        : {:.2f}\n", bonus);
}

void MilitaryManagement::inputData() {
    string ln, comp, rnk, unt, dist, pos;
    int yrs; double bon;
    Date bd, sd;

    cout << "Last name: ";   
    getline(cin, ln);

    cout << "Company: ";     
    getline(cin, comp);

    cout << "Rank: ";        
    getline(cin, rnk);
    cout << "Birth date (DD/MM/YYYY): ";   cin >> bd;  cin.ignore();
    cout << "Service date (DD/MM/YYYY): "; cin >> sd;  cin.ignore();
    cout << "Unit: ";        
    getline(cin, unt);
    cout << "District name: "; 
    getline(cin, dist);
    cout << "Position: ";    
    getline(cin, pos);

    cout << "Years of service: "; cin >> yrs; cin.ignore();
    cout << "Bonus: ";            cin >> bon; cin.ignore();

    setLastName(ln); setCompany(comp); setRank(rnk);
    setBirthDate(bd); setServiceDate(sd); setUnit(unt);
    setDistrictName(dist); setPosition(pos);
    setYearsOfService(yrs); setBonus(bon);
}

string MilitaryManagement::getType() const { return "Management"; }

string MilitaryManagement::toFileLine() const {
    return format("Management|{}|{}|{}|{}|{}|{}|{}|{}|{}|{:.2f}",
        getLastName(), getCompany(), getRank(),
        getBirthDate().toString(), getServiceDate().toString(), getUnit(),
        districtName, position, yearsOfService, bonus);
}

MilitaryManagement MilitaryManagement::fromFileLine(const string& line) {
    istringstream ss(line);
    string token[10];
    for (int i = 0; i < 10; i++) getline(ss, token[i], '|');
    return MilitaryManagement(token[0], token[1], token[2],
        Date::fromString(token[3]), Date::fromString(token[4]), token[5],
        token[6], token[7], stoi(token[8]), stod(token[9]));
}
