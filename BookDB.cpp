#include "BookDB.h"
#include <iostream>
using namespace std;

BookDB::BookDB(const string& dsn) {
    dsnName = dsn;
    hEnv = nullptr;
    hDbc = nullptr;
    isConnected = false;
}

bool BookDB::connect() {
    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);
    SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);

    SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);

    SQLRETURN ret = SQLConnectA(
        hDbc,
        (SQLCHAR*)dsnName.c_str(), SQL_NTS,
        NULL, 0,
        NULL, 0
    );

    if (SQL_SUCCEEDED(ret)) {
        cout << "✔ Connected to Books DB\n";
        isConnected = true;
        return true;
    }

    cout << "❌ Failed to connect Books DB\n";
    return false;
}

void BookDB::disconnect() {
    if (isConnected) SQLDisconnect(hDbc);
    if (hDbc) SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
    if (hEnv) SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
}

bool BookDB::insertBook(const Book& b) {
    if (!isConnected) return false;

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[500];
    sprintf(sql,
        "INSERT INTO Books (id, title, quantity) "
        "VALUES ('%s','%s', %d)",
        b.getId().c_str(),
        b.getTitle().c_str(),
        b.getQuantity()
    );

    SQLRETURN ret = SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS);
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);

    return SQL_SUCCEEDED(ret);
}

bool BookDB::updateBook(const Book& b) {
    if (!isConnected) return false;

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[500];
    sprintf(sql,
        "UPDATE Books SET "
        "title='%s', quantity=%d "
        "WHERE id='%s'",
        b.getTitle().c_str(),
        b.getQuantity(),
        b.getId().c_str()
    );

    SQLRETURN ret = SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS);
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);

    return SQL_SUCCEEDED(ret);
}

bool BookDB::deleteBook(const string& id) {
    if (!isConnected) return false;

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[200];
    sprintf(sql, "DELETE FROM Books WHERE id='%s'", id.c_str());

    SQLRETURN ret = SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS);
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);

    return SQL_SUCCEEDED(ret);
}

bool BookDB::getBook(const string& id, Book& out) {
    if (!isConnected) return false;

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    string query = "SELECT id, title, quantity FROM Books WHERE id='" + id + "'";

    if (!SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)query.c_str(), SQL_NTS)))
        return false;

    char bid[50], title[200];
    int qty;

    if (SQLFetch(stmt) == SQL_SUCCESS) {
        SQLGetData(stmt, 1, SQL_C_CHAR, bid, 50, NULL);
        SQLGetData(stmt, 2, SQL_C_CHAR, title, 200, NULL);
        SQLGetData(stmt, 3, SQL_C_SLONG, &qty, 0, NULL);

        out = Book(bid, title, qty);
        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
        return true;
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return false;
}

vector<Book> BookDB::getAllBooks() {
    vector<Book> list;

    if (!isConnected) return list;

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    SQLExecDirectA(stmt, (SQLCHAR*)"SELECT * FROM Books", SQL_NTS);

    char bid[50], title[200];
    int qty;

    while (SQLFetch(stmt) == SQL_SUCCESS) {
        SQLGetData(stmt, 1, SQL_C_CHAR, bid, 50, NULL);
        SQLGetData(stmt, 2, SQL_C_CHAR, title, 200, NULL);
        SQLGetData(stmt, 3, SQL_C_SLONG, &qty, 0, NULL);

        list.push_back(Book(bid, title, qty));
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return list;
}
