#pragma once
#include <string>
#include <iostream>
#include "EmployeeRole.h"
using namespace std;

struct BirthDate {
    int day;
    int month;
    int year;
};

class Employee {
private:
    string employeeId;
    string fullName;
    string gender;
    BirthDate birth;
    string address;
    string phoneNumber;
    string email;
    EmployeeRole role;
    string startDate;
    bool locked;

public:
    Employee();
    Employee(const string& id,
        const string& name,
        const string& gender,
        int d, int m, int y,
        const string& addr,
        const string& phone,
        const string& mail,
        EmployeeRole r,
        const string& start,
        bool isLocked = false);

    // SET
    void setEmployeeID(const string&);
    void setFullName(const string&);
    void setGender(const string&);
    void setBirth(int d, int m, int y);
    void setAddress(const string&);
    void setPhoneNumber(const string&);
    void setEmail(const string&);
    void setRole(EmployeeRole);
    void setStartDate(const string&);

    // GET
    string getEmployeeId() const;
    string getFullName() const;
    string getGender() const;
    BirthDate getBirth() const;
    string getDOB() const;
    string getAddress() const;
    string getPhoneNumber() const;
    string getEmail() const;
    EmployeeRole getRole() const;
    string getStartDate() const;

    bool isLocked() const;
    void lockAccount();
    void unlockAccount();

    void printInfo() const;
};
