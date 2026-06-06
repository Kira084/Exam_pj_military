#include "ContractService.h"
#include <sstream>

ContractService::ContractService()
    : Soldier(), contractPeriod(0), contractDate(), protocolNumber(""), salary(0.0) {
}

ContractService::ContractService(const string& lastName, const string& company, const string& rank,
    const Date& birthDate, const Date& serviceDate, const string& unit,
    int contractPeriod, const Date& contractDate,
    const string& protocolNumber, double salary)
    : Soldier(lastName, company, rank, birthDate, serviceDate, unit),
    contractPeriod(contractPeriod), contractDate(contractDate),
    protocolNumber(protocolNumber), salary(salary) {
}

ContractService::ContractService(const ContractService& other)
    : Soldier(other), contractPeriod(other.contractPeriod), contractDate(other.contractDate),
    protocolNumber(other.protocolNumber), salary(other.salary) {
}

ContractService::~ContractService() {}

int ContractService::getContractPeriod() const { return contractPeriod; }
Date ContractService::getContractDate()   const { return contractDate; }
string ContractService::getProtocolNumber() const { return protocolNumber; }
double ContractService::getSalary()         const { return salary; }

void ContractService::setContractPeriod(int v) { if (v <= 0)    throw invalid_argument("Contract period must be positive");    contractPeriod = v; }
void ContractService::setContractDate(const Date& v) { contractDate = v; }
void ContractService::setProtocolNumber(const string& v) { if (v.empty()) throw invalid_argument("Protocol number cannot be empty");     protocolNumber = v; }
void ContractService::setSalary(double v) { if (v < 0)     throw invalid_argument("Salary cannot be negative");           salary = v; }

bool ContractService::operator==(const ContractService& o) const {
    return getLastName() == o.getLastName() && protocolNumber == o.protocolNumber;
}

void ContractService::print() const {
    cout << format("  [Contract Service]\n");
    cout << *static_cast<const Soldier*>(this);
    cout << format("  Contract period : {} months\n", contractPeriod)
        << format("  Contract date   : {}\n", contractDate.toString())
        << format("  Protocol number : {}\n", protocolNumber)
        << format("  Salary          : {:.2f}\n", salary);
}

void ContractService::inputData() {
    string ln, comp, rnk, unt, proto;
    int period; double sal;
    Date bd, sd, cd;

    cout << "Last name: ";  
    getline(cin, ln);
    cout << "Company: ";   
    getline(cin, comp);
    cout << "Rank: ";      
    getline(cin, rnk);
    cout << "Birth date (DD/MM/YYYY): ";    cin >> bd; cin.ignore();
    cout << "Service date (DD/MM/YYYY): ";  cin >> sd; cin.ignore();
    cout << "Unit: ";        
    getline(cin, unt);
    cout << "Contract period (months): "; cin >> period; cin.ignore();
    cout << "Contract date (DD/MM/YYYY): "; cin >> cd; cin.ignore();
    cout << "Protocol number: "; 
    getline(cin, proto);
    cout << "Salary: ";          cin >> sal; cin.ignore();

    setLastName(ln); setCompany(comp); setRank(rnk);
    setBirthDate(bd); setServiceDate(sd); setUnit(unt);
    setContractPeriod(period); setContractDate(cd);
    setProtocolNumber(proto); setSalary(sal);
}

string ContractService::getType() const { return "Contract"; }

string ContractService::toFileLine() const {
    return format("Contract|{}|{}|{}|{}|{}|{}|{}|{}|{}|{:.2f}",
        getLastName(), getCompany(), getRank(),
        getBirthDate().toString(), getServiceDate().toString(), getUnit(),
        contractPeriod, contractDate.toString(), protocolNumber, salary);
}

ContractService ContractService::fromFileLine(const string& line) {
    istringstream ss(line);
    string token[11];
    for (int i = 0; i < 11; i++) getline(ss, token[i], '|');
    return ContractService(token[0], token[1], token[2],
        Date::fromString(token[3]), Date::fromString(token[4]), token[5],
        stoi(token[6]), Date::fromString(token[7]), token[8], stod(token[9]));
}
