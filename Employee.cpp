#include "Employee.h"

Employee::Employee() {
    employeeId = "";
    fullName = "";
    gender = "";
    birth = { 1,1,2000 };
    address = "";
    phoneNumber = "";
    email = "";
    role = EmployeeRole::Employee;
    startDate = "";
    locked = false;
}

Employee::Employee(const string& id,
    const string& name,
    const string& gender,
    int d, int m, int y,
    const string& addr,
    const string& phone,
    const string& mail,
    EmployeeRole r,
    const string& start,
    bool isLocked)
{
    employeeId = id;
    fullName = name;
    this->gender = gender;
    birth = { d, m, y };
    address = addr;
    phoneNumber = phone;
    email = mail;
    role = r;
    startDate = start;
    locked = isLocked;
}

// SET
void Employee::setEmployeeID(const string& id) { employeeId = id; }
void Employee::setFullName(const string& name) { fullName = name; }
void Employee::setGender(const string& g) { gender = g; }
void Employee::setBirth(int d, int m, int y) { birth = { d, m, y }; }
void Employee::setAddress(const string& a) { address = a; }
void Employee::setPhoneNumber(const string& p) { phoneNumber = p; }
void Employee::setEmail(const string& e) { email = e; }
void Employee::setRole(EmployeeRole r) { role = r; }
void Employee::setStartDate(const string& s) { startDate = s; }

// GET
string Employee::getEmployeeId() const { return employeeId; }
string Employee::getFullName() const { return fullName; }
string Employee::getGender() const { return gender; }
BirthDate Employee::getBirth() const { return birth; }

string Employee::getDOB() const {
    return to_string(birth.day) + "/" +
        to_string(birth.month) + "/" +
        to_string(birth.year);
}

string Employee::getAddress() const { return address; }
string Employee::getPhoneNumber() const { return phoneNumber; }
string Employee::getEmail() const { return email; }
EmployeeRole Employee::getRole() const { return role; }
string Employee::getStartDate() const { return startDate; }

bool Employee::isLocked() const { return locked; }
void Employee::lockAccount() { locked = true; }
void Employee::unlockAccount() { locked = false; }

// PRINT
void Employee::printInfo() const {
    cout << "\n===== EMPLOYEE INFO =====\n";
    cout << "ID: " << employeeId << endl;
    cout << "Name: " << fullName << endl;
    cout << "Gender: " << gender << endl;
    cout << "Birth: " << getDOB() << endl;
    cout << "Address: " << address << endl;
    cout << "Phone: " << phoneNumber << endl;
    cout << "Email: " << email << endl;
    cout << "Role: " << roleToString(role) << endl;
    cout << "Start: " << startDate << endl;
    cout << "Locked: " << (locked ? "YES" : "NO") << endl;
    cout << "==========================\n";
}
