#pragma once
#include <string>
#include <vector>
#include <sqlext.h>
#include "Book.h"
using namespace std;

class BookDB {
private:
    SQLHENV hEnv;
    SQLHDBC hDbc;
    bool isConnected;
    string dsnName;

public:
    BookDB(const string& dsn = "LibraryDB");

    bool connect();
    void disconnect();

    bool insertBook(const Book& b);
    bool updateBook(const Book& b);
    bool deleteBook(const string& id);
    bool getBook(const string& id, Book& out);
    vector<Book> getAllBooks();
};
