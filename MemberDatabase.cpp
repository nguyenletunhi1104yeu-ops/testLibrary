#include "MemberDatabase.h"
#include <iostream>
using namespace std;

MemberDatabase::MemberDatabase(const string& dsn) {
    this->dsn = dsn;
    hEnv = nullptr;
    hDbc = nullptr;
}

bool MemberDatabase::connect() {
    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);
    SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);

    SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);

    SQLRETURN ret = SQLConnectA(
        hDbc,
        (SQLCHAR*)dsn.c_str(), SQL_NTS,
        NULL, 0,
        NULL, 0
    );

    if (SQL_SUCCEEDED(ret)) {
        return true;
    }

    return false;
}

void MemberDatabase::disconnect() {
    if (hDbc) SQLDisconnect(hDbc);
    if (hDbc) SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
    if (hEnv) SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
}

bool MemberDatabase::insertMember(const Member& member) {
    if (!hDbc) return false;

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[500];
    sprintf(sql,
        "INSERT INTO Members (MemberID, FullName, Username, Password, Email, PhoneNumber, IsActive, Role) "
        "VALUES ('%s', '%s', '%s', '%s', '%s', '%s', %d, '%s')",
        member.getMemberID().c_str(),
        member.getFullName().c_str(),
        member.getUsername().c_str(),
        member.getPassword().c_str(),
        member.getEmail().c_str(),
        member.getPhoneNumber().c_str(),
        member.getIsActive(),
        member.getRole().c_str()
    );

    bool result = SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS));
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return result;
}

bool MemberDatabase::updateMember(const Member& member) {
    if (!hDbc) return false;

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[500];
    sprintf(sql,
        "UPDATE Members SET FullName='%s', Username='%s', Password='%s', Email='%s', PhoneNumber='%s', IsActive=%d, Role='%s' "
        "WHERE MemberID='%s'",
        member.getFullName().c_str(),
        member.getUsername().c_str(),
        member.getPassword().c_str(),
        member.getEmail().c_str(),
        member.getPhoneNumber().c_str(),
        member.getIsActive(),
        member.getRole().c_str(),
        member.getMemberID().c_str()
    );

    bool result = SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS));
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return result;
}

bool MemberDatabase::deleteMember(const string& id) {
    if (!hDbc) return false;

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[200];
    sprintf(sql, "DELETE FROM Members WHERE MemberID='%s'", id.c_str());

    bool result = SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS));
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return result;
}

bool MemberDatabase::findMember(const string& id, Member& member) {
    if (!hDbc) return false;

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[200];
    sprintf(sql, "SELECT * FROM Members WHERE MemberID='%s'", id.c_str());

    bool result = SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS));

    if (result) {
        SQLFetch(stmt);
        member.setMemberID(id);
        member.setFullName("Full Name");
        member.setUsername("Username");
        member.setPassword("Password");
        member.setEmail("Email");
        member.setPhoneNumber("Phone");
        member.setIsActive(true);
        member.setRole("Member");
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return result;
}
