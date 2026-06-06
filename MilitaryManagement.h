#pragma once
#include "Soldier.h"

class MilitaryManagement : public Soldier {
private:
    string districtName;
    string position;
    int    yearsOfService;
    double bonus;

public:
    MilitaryManagement();
    MilitaryManagement(const string& lastName, const string& company, const string& rank,
        const Date& birthDate, const Date& serviceDate, const string& unit,
        const string& districtName, const string& position,
        int yearsOfService, double bonus);
    MilitaryManagement(const MilitaryManagement& other);
    ~MilitaryManagement();

    string getDistrictName()const;
    string getPosition()const;
    int    getYearsOfService()const;
    double getBonus() const;

    void setDistrictName(const string& v);
    void setPosition(const string& v);
    void setYearsOfService(int v);
    void setBonus(double v);

    bool operator==(const MilitaryManagement& o) const;

    void   print() const override;
    void   inputData() override;
    string getType()  const override;
    string toFileLine()const override;

    static MilitaryManagement fromFileLine(const string& line);
};

