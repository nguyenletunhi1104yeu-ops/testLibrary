#pragma once
#include <string>
#include <vector>
#include <sqlext.h>
#include "loan.h"
#include "BookWarehouse.h"
using namespace std;

class LibraryManager {
private:
    SQLHENV hEnv;
    SQLHDBC hDbc;
    bool isConnected;
    string dsnName;

    BookWarehouse warehouse; // cập nhật tồn kho

    time_t addDays(time_t date, int days);

public:
    LibraryManager(const string& dsn = "LibraryDSN");

    bool connect();
    void disconnect();

    bool borrowBook(const string& bookID, const string& memberID);
    bool returnBook(const string& loanID);
    bool extendLoan(const string& loanID);
    bool reserveBook(const string& bookID, const string& memberID);

    vector<Loan> getAllLoans();
    void showAllLoans();

    void checkFines();
};
