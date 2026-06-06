#pragma once
#include "Soldier.h"

class Awarded : public Soldier {
private:
    string awardName;
    double prize;
    double bonus;

public:
    Awarded();
    Awarded(const string& lastName, const string& company, const string& rank,
        const Date& birthDate, const Date& serviceDate, const string& unit,
        const string& awardName, double prize, double bonus);
    Awarded(const Awarded& other);
    ~Awarded();

    string getAwardName() const;
    double getPrize()  const;
    double getBonus() const;

    void setAwardName(const string& v);
    void setPrize(double v);
    void setBonus(double v);

    bool operator==(const Awarded& o) const;

    void   print()  const override;
    void   inputData()   override;
    string getType()  const override;
    string toFileLine() const override;

    static Awarded fromFileLine(const string& line);
};
