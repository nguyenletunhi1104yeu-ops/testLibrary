#pragma once
#include <string>
#include <sqlext.h>
using namespace std;

class BookWarehouse {
private:
    SQLHENV hEnv;
    SQLHDBC hDbc;
    string dsnName;

public:
    BookWarehouse(const string& dsn = "LibraryDSN");

    bool connect();
    void disconnect();

    bool updateStock(const string& bookID, int newQuantity);
    int getStock(const string& bookID);
};
