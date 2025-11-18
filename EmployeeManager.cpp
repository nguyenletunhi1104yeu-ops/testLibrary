#include "EmployeeManager.h"
#include <iostream>
using namespace std;

EmployeeManager::EmployeeManager(const string& dsn)
{
    dsnName = dsn;
    isConnected = false;
    hEnv = SQL_NULL_HENV;
    hDbc = SQL_NULL_HDBC;
}

EmployeeManager::~EmployeeManager()
{
    disconnect();
}

bool EmployeeManager::connect()
{
    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);
    SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);

    SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);

    SQLRETURN ret = SQLConnectA(
        hDbc,
        (SQLCHAR*)dsnName.c_str(), SQL_NTS,
        NULL, 0,
        NULL, 0
    );

    if (SQL_SUCCEEDED(ret)) {
        isConnected = true;
        cout << "✔ Connected to Access DB\n";
        return true;
    }

    cout << "❌ Cannot connect to Access\n";
    return false;
}

void EmployeeManager::disconnect()
{
    if (isConnected) SQLDisconnect(hDbc);
    if (hDbc) SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
    if (hEnv) SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
    isConnected = false;
}

bool EmployeeManager::addEmployee(const Employee& emp)
{
    if (!isConnected) return false;

    char sql[800];
    sprintf(sql,
        "INSERT INTO Employees "
        "(employeeID, fullName, gender, birthDay, birthMonth, birthYear, "
        "address, phoneNumber, email, role, startDate, locked) "
        "VALUES ('%s','%s','%s', %d, %d, %d, '%s','%s','%s','%s','%s', %d)",
        emp.getEmployeeId().c_str(),
        emp.getFullName().c_str(),
        emp.getGender().c_str(),
        emp.getBirth().day,
        emp.getBirth().month,
        emp.getBirth().year,
        emp.getAddress().c_str(),
        emp.getPhoneNumber().c_str(),
        emp.getEmail().c_str(),
        roleToString(emp.getRole()).c_str(),
        emp.getStartDate().c_str(),
        emp.isLocked() ? 1 : 0
    );

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    bool ok = SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS));
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);

    return ok;
}
bool EmployeeManager::deleteEmployee(const string& empID)
{
    if (!isConnected) return false;

    SQLHSTMT stmt;
    if (SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt) != SQL_SUCCESS)
        return false;

    char sql[300];
    sprintf(sql,
        "DELETE FROM Employees WHERE employeeID='%s'",
        empID.c_str()
    );

    SQLRETURN ret = SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS);
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);

    return SQL_SUCCEEDED(ret);
}

bool EmployeeManager::updateEmployee(const Employee& emp)
{
    if (!isConnected) return false;

    char sql[800];
    sprintf(sql,
        "UPDATE Employees SET "
        "fullName='%s', gender='%s', birthDay=%d, birthMonth=%d, birthYear=%d, "
        "address='%s', phoneNumber='%s', email='%s', role='%s', startDate='%s', locked=%d "
        "WHERE employeeID='%s'",
        emp.getFullName().c_str(),
        emp.getGender().c_str(),
        emp.getBirth().day,
        emp.getBirth().month,
        emp.getBirth().year,
        emp.getAddress().c_str(),
        emp.getPhoneNumber().c_str(),
        emp.getEmail().c_str(),
        roleToString(emp.getRole()).c_str(),
        emp.getStartDate().c_str(),
        emp.isLocked() ? 1 : 0,
        emp.getEmployeeId().c_str()
    );

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    bool ok = SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS));
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);

    return ok;
}

bool EmployeeManager::findEmployee(const string& id, Employee& outEmp)
{
    if (!isConnected) return false;

    string query =
        "SELECT employeeID, fullName, gender, birthDay, birthMonth, birthYear, "
        "address, phoneNumber, email, role, startDate, locked "
        "FROM Employees WHERE employeeID='" + id + "'";

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    if (!SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)query.c_str(), SQL_NTS)))
        return false;

    char cid[50], name[100], gender[20], addr[200], phone[50], mail[100], roleTxt[50], start[50];
    int bd, bm, by, locked;

    if (SQLFetch(stmt) == SQL_SUCCESS) {

        SQLGetData(stmt, 1, SQL_C_CHAR, cid, 50, NULL);
        SQLGetData(stmt, 2, SQL_C_CHAR, name, 100, NULL);
        SQLGetData(stmt, 3, SQL_C_CHAR, gender, 20, NULL);
        SQLGetData(stmt, 4, SQL_C_SLONG, &bd, 0, NULL);
        SQLGetData(stmt, 5, SQL_C_SLONG, &bm, 0, NULL);
        SQLGetData(stmt, 6, SQL_C_SLONG, &by, 0, NULL);
        SQLGetData(stmt, 7, SQL_C_CHAR, addr, 200, NULL);
        SQLGetData(stmt, 8, SQL_C_CHAR, phone, 50, NULL);
        SQLGetData(stmt, 9, SQL_C_CHAR, mail, 100, NULL);
        SQLGetData(stmt, 10, SQL_C_CHAR, roleTxt, 50, NULL);
        SQLGetData(stmt, 11, SQL_C_CHAR, start, 50, NULL);
        SQLGetData(stmt, 12, SQL_C_SLONG, &locked, 0, NULL);

        outEmp = Employee(cid, name, gender, bd, bm, by, addr, phone, mail,
                          toRole(roleTxt), start, locked == 1);

        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
        return true;
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return false;
}

vector<Employee> EmployeeManager::getAllEmployees()
{
    vector<Employee> list;

    if (!isConnected) return list;

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    if (!SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)"SELECT * FROM Employees", SQL_NTS)))
        return list;

    while (SQLFetch(stmt) == SQL_SUCCESS) {
        char id[50], name[200], gender[20], addr[200], phone[50], mail[100], roleTxt[50], start[50];
        int bd, bm, by, locked;

        SQLGetData(stmt, 1, SQL_C_CHAR, id, 50, NULL);
        SQLGetData(stmt, 2, SQL_C_CHAR, name, 200, NULL);
        SQLGetData(stmt, 3, SQL_C_CHAR, gender, 20, NULL);
        SQLGetData(stmt, 4, SQL_C_SLONG, &bd, 0, NULL);
        SQLGetData(stmt, 5, SQL_C_SLONG, &bm, 0, NULL);
        SQLGetData(stmt, 6, SQL_C_SLONG, &by, 0, NULL);
        SQLGetData(stmt, 7, SQL_C_CHAR, addr, 200, NULL);
        SQLGetData(stmt, 8, SQL_C_CHAR, phone, 50, NULL);
        SQLGetData(stmt, 9, SQL_C_CHAR, mail, 100, NULL);
        SQLGetData(stmt, 10, SQL_C_CHAR, roleTxt, 50, NULL);
        SQLGetData(stmt, 11, SQL_C_CHAR, start, 50, NULL);
        SQLGetData(stmt, 12, SQL_C_SLONG, &locked, 0, NULL);

        Employee emp(id, name, gender, bd, bm, by, addr, phone, mail,
                     toRole(roleTxt), start, locked == 1);

        list.push_back(emp);
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return list;
}

bool EmployeeManager::lockEmployee(const string& empID)
{
    Employee emp;
    if (!findEmployee(empID, emp)) return false;

    emp.lockAccount();
    return updateEmployee(emp);
}

bool EmployeeManager::unlockEmployee(const string& empID)
{
    Employee emp;
    if (!findEmployee(empID, emp)) return false;

    emp.unlockAccount();
    return updateEmployee(emp);
}
