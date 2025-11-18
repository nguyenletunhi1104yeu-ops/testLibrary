#pragma once
#include <string>
#include <vector>
#include <sqlext.h>
#include "Employee.h"
using namespace std;

class EmployeeManager {
private:
    SQLHENV hEnv;      // Handle môi trường ODBC
    SQLHDBC hDbc;      // Handle kết nối ODBC
    bool isConnected;  // trạng thái kết nối
    string dsnName;    // tên DSN để kết nối Access

public:
    // Constructor + Destructor
    EmployeeManager(const string& dsn = "LibraryDB");
    ~EmployeeManager();

    // ===== CONNECT / DISCONNECT =====
    bool connect();
    void disconnect();

    // ===== CRUD =====
    bool addEmployee(const Employee& emp);
    bool updateEmployee(const Employee& emp);
    bool deleteEmployee(const string& empID);

    // ===== QUERY =====
    bool findEmployee(const string& id, Employee& outEmp);  // lấy 1 bản ghi
    vector<Employee> getAllEmployees();                     // lấy nhiều bản ghi

    // ===== LOCK =====
    bool lockEmployee(const string& empID);
    bool unlockEmployee(const string& empID);
};
