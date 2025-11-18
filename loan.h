#pragma once
#include <string>
#include <ctime>
using namespace std;

struct Loan {
    string loanID;
    string bookID;
    string memberID;
    time_t borrowDate;
    time_t dueDate;
    time_t returnDate;
    bool returned;
    bool reserved;

    Loan() :
        borrowDate(0), dueDate(0), returnDate(0),
        returned(false), reserved(false) {
    }
};
