#pragma once
#include <string>
using namespace std;

class Book {
private:
    string id;
    string title;
    int quantity;

public:
    Book() : quantity(0) {}

    Book(const string& id, const string& title, int qty)
        : id(id), title(title), quantity(qty) {
    }

    // GETTERS
    string getId() const { return id; }
    string getTitle() const { return title; }
    int getQuantity() const { return quantity; }

    // SETTERS
    void setId(const string& v) { id = v; }
    void setTitle(const string& v) { title = v; }
    void setQuantity(int v) { quantity = v; }
};
