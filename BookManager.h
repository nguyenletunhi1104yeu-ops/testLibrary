#pragma once
#include "BookDB.h"

class BookManager {
private:
    BookDB db;

public:
    BookManager() : db("LibraryDB") {}

    void connectDB() { db.connect(); }
    void disconnectDB() { db.disconnect(); }

    void addBookUI();
    void updateBookUI();
    void deleteBookUI();
    void findBookUI();
    void showAllBooksUI();
};
