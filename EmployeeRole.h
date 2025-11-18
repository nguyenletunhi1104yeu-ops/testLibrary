#pragma once
#include <string>
#include <algorithm>

using namespace std;

enum class EmployeeRole {
    Employee,
    Manager,
    Librarian,
    Admin
};

// ENUM → string
inline string roleToString(EmployeeRole role) {
    switch (role) {
    case EmployeeRole::Employee:  return "Employee";
    case EmployeeRole::Manager:   return "Manager";
    case EmployeeRole::Librarian: return "Librarian";
    case EmployeeRole::Admin:     return "Admin";
    }
    return "Employee";
}

// string → ENUM
inline EmployeeRole toRole(const string& roleStr) {
    string s = roleStr;
    transform(s.begin(), s.end(), s.begin(), ::tolower);

    if (s == "manager")   return EmployeeRole::Manager;
    if (s == "librarian") return EmployeeRole::Librarian;
    if (s == "admin")     return EmployeeRole::Admin;

    return EmployeeRole::Employee;
}
