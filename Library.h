#ifndef LIBRARY_H
#define LIBRARY_H

#include "loan.h"
#include <ctime>
#include <iostream>
using namespace std;

#define MAX 100
#define LOAN_DAYS 14
#define EXTEND_DAYS 7
#define FINE_PER_DAY 5000

class Library {
private:
    Loan loans[MAX];
    int loanCount;

    time_t addDays(time_t date, int days);

public:
    Library();

    void borrowBook();
    void returnBook();
    void extendLoan();
    void reserveBook();
    void checkFines();
    void showAll();
};

#endif
