#pragma once
#include <iostream>
#include <string>
#include <format>
#include "Date.h"

using namespace std;



class Soldier {
private:
    string lastName;   
    string company;     
    string rank;       
    Date   birthDate;   
    Date   serviceDate; 
    string unit;        

    static int totalCount; 

public:
 
    Soldier();
    Soldier(const string& lastName, const string& company, const string& rank,
        const Date& birthDate, const Date& serviceDate, const string& unit);
    Soldier(const Soldier& other);

  
    virtual ~Soldier();

 
    string getLastName() const;
    string getCompany()const;
    string getRank()const;
    Date   getBirthDate()const;
    Date   getServiceDate()const;
    string getUnit()const;

    void setLastName(const string& v);
    void setCompany(const string& v);
    void setRank(const string& v);
    void setBirthDate(const Date& v);
    void setServiceDate(const Date& v);
    void setUnit(const string& v);


    static int getTotalCount();


    bool operator==(const Soldier& o) const;
    bool operator< (const Soldier& o) const; 
    friend ostream& operator<<(ostream& os, const Soldier& s);

   
    virtual void print()const = 0;
    virtual void inputData() = 0;
    virtual string getType() const = 0;
    virtual string toFileLine()const = 0;
};
