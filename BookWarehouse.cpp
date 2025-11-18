#include "BookWarehouse.h"
#include <iostream>
using namespace std;

BookWarehouse::BookWarehouse(const string& dsn) {
    dsnName = dsn;
    hEnv = nullptr;
    hDbc = nullptr;
}

bool BookWarehouse::connect() {
    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);
    SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);

    SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);
    SQLRETURN ret = SQLConnectA(
        hDbc, (SQLCHAR*)dsnName.c_str(), SQL_NTS,
        NULL, 0, NULL, 0
    );

    return SQL_SUCCEEDED(ret);
}

void BookWarehouse::disconnect() {
    SQLDisconnect(hDbc);
    SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
    SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
}

bool BookWarehouse::updateStock(const string& bookID, int newQty) {
    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[200];
    sprintf(sql,
        "UPDATE Books SET quantity=%d WHERE id='%s'",
        newQty, bookID.c_str()
    );

    bool ok = SQL_SUCCEEDED(
        SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS)
    );

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return ok;
}

int BookWarehouse::getStock(const string& bookID) {
    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[200];
    sprintf(sql, "SELECT quantity FROM Books WHERE id='%s'", bookID.c_str());

    if (!SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS)))
        return -1;

    int qty = -1;
    SQLFetch(stmt);
    SQLGetData(stmt, 1, SQL_C_SLONG, &qty, 0, NULL);

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return qty;
}
