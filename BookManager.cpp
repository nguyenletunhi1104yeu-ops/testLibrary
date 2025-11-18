#include "BookManager.h"
#include <iostream>
using namespace std;

void BookManager::addBookUI() {
    string id, title;
    int qty;

    cout << "Nhap ID: ";
    cin >> id;
    cin.ignore();
    cout << "Nhap tieu de sach: ";
    getline(cin, title);
    cout << "Nhap so luong: ";
    cin >> qty;

    Book b(id, title, qty);

    if (db.insertBook(b))
        cout << "Them sach thanh cong!\n";
    else
        cout << "Them sach that bai!\n";
}

void BookManager::updateBookUI() {
    string id;
    cout << "Nhap ID sach can cap nhat: ";
    cin >> id;

    Book b;
    if (!db.getBook(id, b)) {
        cout << " Khong tim thay sach!\n";
        return;
    }

    string title;
    int qty;

    cout << "Nhap tieu de moi: ";
    cin.ignore();
    getline(cin, title);
    cout << "Nhap so luong moi: ";
    cin >> qty;

    b.setTitle(title);
    b.setQuantity(qty);

    if (db.updateBook(b))
        cout << "Cap nhat thanh cong!\n";
    else
        cout << "Cap nhat that bai!\n";
}

void BookManager::deleteBookUI() {
    string id;
    cout << "Nhap ID sach can xoa: ";
    cin >> id;

    if (db.deleteBook(id))
        cout << "✔ Da xoa sach!\n";
    else
        cout << "❌ Xoa that bai!\n";
}

void BookManager::findBookUI() {
    string id;
    cout << "Nhap ID sach: ";
    cin >> id;

    Book b;
    if (db.getBook(id, b)) {
        cout << "ID: " << b.getId() << endl;
        cout << "Title: " << b.getTitle() << endl;
        cout << "Quantity: " << b.getQuantity() << endl;
    }
    else {
        cout << "❌ Khong tim thay sach!\n";
    }
}

void BookManager::showAllBooksUI() {
    vector<Book> list = db.getAllBooks();

    cout << "=== Danh sach sach ===\n";

    for (auto& b : list) {
        cout << b.getId() << " - " << b.getTitle()
            << " (x" << b.getQuantity() << ")\n";
    }
}
