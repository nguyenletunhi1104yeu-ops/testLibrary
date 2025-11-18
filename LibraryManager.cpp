#include "LibraryManager.h"
#include <iostream>
#include <ctime>
#include <sqlext.h>
using namespace std;

LibraryManager::LibraryManager(const string& dsn)
    : dsnName(dsn), warehouse(dsn)
{
    hEnv = nullptr;
    hDbc = nullptr;
    isConnected = false;
}

// ===== CONNECT =====
bool LibraryManager::connect() {
    warehouse.connect();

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
        cout << "✔ Connected to Loan DB\n";
        return true;
    }

    cout << "❌ Failed to connect Loan DB\n";
    return false;
}

// ===== DISCONNECT =====
void LibraryManager::disconnect() {
    warehouse.disconnect();

    if (isConnected) SQLDisconnect(hDbc);
    if (hDbc) SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
    if (hEnv) SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
}

// ===== HÀM HỖ TRỢ =====
time_t LibraryManager::addDays(time_t t, int d) {
    return t + d * 24 * 60 * 60;
}

bool LibraryManager::borrowBook(const string& bookID, const string& memberID)
{
    if (!isConnected) return false;

    // Kiểm tra tồn kho
    int stock = warehouse.getStock(bookID);
    if (stock <= 0) {
        cout << "❌ Sach het hang!\n";
        return false;
    }

    // Tạo LoanID
    string loanID = "L" + to_string(time(0));

    time_t now = time(0);
    time_t due = addDays(now, 14);  // Loan period is 14 days

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[500];
    sprintf(sql,
        "INSERT INTO Loans "
        "(LoanID, BookID, MemberID, BorrowDate, DueDate, Returned, Reserved) "
        "VALUES ('%s','%s','%s', NOW(), DATEADD('d',14, NOW()), 0, 0)",
        loanID.c_str(),
        bookID.c_str(),
        memberID.c_str()
    );

    bool ok = SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS));
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);

    if (ok) {
        warehouse.updateStock(bookID, stock - 1); // Update stock after borrowing
        cout << "✔ Muon sach thanh cong!\n";
    }

    return ok;
}

bool LibraryManager::returnBook(const string& loanID)
{
    if (!isConnected) return false;

    // Retrieve loan details
    vector<Loan> all = getAllLoans();
    string bookID = "";
    for (auto& l : all) {
        if (l.loanID == loanID) {
            bookID = l.bookID;
            break;
        }
    }

    if (bookID == "") {
        cout << "❌ LoanID khong ton tai!\n";
        return false;
    }

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[300];
    sprintf(sql,
        "UPDATE Loans SET Returned=1, ReturnDate=NOW() WHERE LoanID='%s'",
        loanID.c_str()
    );

    bool ok = SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS));
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);

    if (ok) {
        int qty = warehouse.getStock(bookID);
        warehouse.updateStock(bookID, qty + 1);  // Update stock after returning
        cout << "✔ Tra sach thanh cong!\n";
    }

    return ok;
}

bool LibraryManager::extendLoan(const string& loanID)
{
    if (!isConnected) return false;

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[300];
    sprintf(sql,
        "UPDATE Loans SET DueDate = DATEADD('d', 7, DueDate) "
        "WHERE LoanID='%s'",
        loanID.c_str()
    );

    bool ok = SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS));
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);

    if (ok) cout << "✔ Gia han thanh cong!\n";
    else cout << "❌ Loi gia han.\n";

    return ok;
}

bool LibraryManager::reserveBook(const string& bookID, const string& memberID)
{
    string loanID = "R" + to_string(time(0));  // Use 'R' for reserved loans

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    char sql[500];
    sprintf(sql,
        "INSERT INTO Loans (LoanID, BookID, MemberID, BorrowDate, Returned, Reserved) "
        "VALUES('%s','%s','%s',NOW(),0,1)",
        loanID.c_str(),
        bookID.c_str(),
        memberID.c_str()
    );

    bool ok = SQL_SUCCEEDED(SQLExecDirectA(stmt, (SQLCHAR*)sql, SQL_NTS));
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);

    if (ok) cout << "✔ Dat truoc thanh cong!\n";
    return ok;
}

vector<Loan> LibraryManager::getAllLoans()
{
    vector<Loan> list;

    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmt);

    SQLExecDirectA(stmt, (SQLCHAR*)"SELECT * FROM Loans", SQL_NTS);

    char loanID[50], bookID[50], memberID[50];
    TIMESTAMP_STRUCT borrowT, dueT, returnT;
    int returned, reserved;

    while (SQLFetch(stmt) == SQL_SUCCESS)
    {
        Loan l;
        SQLGetData(stmt, 1, SQL_C_CHAR, loanID, 50, NULL);
        SQLGetData(stmt, 2, SQL_C_CHAR, bookID, 50, NULL);
        SQLGetData(stmt, 3, SQL_C_CHAR, memberID, 50, NULL);

        SQLGetData(stmt, 4, SQL_C_TYPE_TIMESTAMP, &borrowT, 0, NULL);
        SQLGetData(stmt, 5, SQL_C_TYPE_TIMESTAMP, &dueT, 0, NULL);
        SQLGetData(stmt, 6, SQL_C_TYPE_TIMESTAMP, &returnT, 0, NULL);

        SQLGetData(stmt, 7, SQL_C_SLONG, &returned, 0, NULL);
        SQLGetData(stmt, 8, SQL_C_SLONG, &reserved, 0, NULL);

        l.loanID = loanID;
        l.bookID = bookID;
        l.memberID = memberID;

        l.borrowDate = mktime((tm*)&borrowT);
        l.dueDate = mktime((tm*)&dueT);

        l.returned = returned;
        l.reserved = reserved;

        list.push_back(l);
    }

    SQLFreeHandle(stmt);
    return list;
}

void LibraryManager::showAllLoans()
{
    vector<Loan> list = getAllLoans();

    for (auto& l : list) {
        cout << "LoanID: " << l.loanID
            << " | Book: " << l.bookID
            << " | Member: " << l.memberID
            << " | Returned: " << (l.returned ? "YES" : "NO")
            << " | Reserved: " << (l.reserved ? "YES" : "NO") << endl;
    }
}

void LibraryManager::checkFines()
{
    time_t now = time(0);

    vector<Loan> list = getAllLoans();

    for (auto& l : list) {
        if (!l.returned && now > l.dueDate) {
            int lateDays = (now - l.dueDate) / (24 * 60 * 60);
            cout << "BookID: " << l.bookID
                << " | Member: " << l.memberID
                << " | Fine: " << lateDays * 5000 << " VND\n";
        }
    }
}
