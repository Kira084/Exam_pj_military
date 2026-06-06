#pragma once
#include "Soldier.h"

class ContractService : public Soldier {
private:
    int contractPeriod;
    Date contractDate;
    string protocolNumber;
    double salary;

public:
    ContractService();
    ContractService(const string& lastName, const string& company, const string& rank,
      const Date& birthDate, const Date& serviceDate, const string& unit,
     int contractPeriod, const Date& contractDate,
        const string& protocolNumber, double salary);
    ContractService(const ContractService& other);
    ~ContractService();

    int getContractPeriod() const;
    Date getContractDate()const;
    string getProtocolNumber() const;
    double getSalary() const;

    void setContractPeriod(int v);
    void setContractDate(const Date& v);
    void setProtocolNumber(const string& v);
    void setSalary(double v);

    bool operator==(const ContractService& o) const;

    void   print() const override;
    void   inputData()override;
    string getType()const override;
    string toFileLine() const override;

    static ContractService fromFileLine(const string& line);
};

