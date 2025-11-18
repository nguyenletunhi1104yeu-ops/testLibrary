#include "Library.h"
#include <ctime>
#include <iostream>

using namespace std;

Library::Library() {
    loanCount = 0;
}

time_t Library::addDays(time_t date, int days) {
    return date + days * 24 * 60 * 60;
}

void Library::borrowBook() {
    if (loanCount >= MAX) {
        cout << "Danh sach day!\n";
        return;
    }

    cout << "Nhap ma sach: ";
    cin >> loans[loanCount].bookID;
    cout << "Nhap ma thanh vien: ";
    cin >> loans[loanCount].memberID;

    loans[loanCount].borrowDate = time(0);
    loans[loanCount].dueDate = addDays(time(0), LOAN_DAYS);
    loans[loanCount].returned = false;
    loans[loanCount].reserved = false;

    loanCount++;
    cout << ">>> Muon sach thanh cong!\n";
}

void Library::returnBook() {
    string bookID, memberID;
    cout << "Nhap ma sach: ";
    cin >> bookID;
    cout << "Nhap ma thanh vien: ";
    cin >> memberID;

    for (int i = 0; i < loanCount; i++) {
        if (loans[i].bookID == bookID && loans[i].memberID == memberID && !loans[i].returned) {
            loans[i].returned = true;
            loans[i].returnDate = time(0);

            if (loans[i].returnDate > loans[i].dueDate) {
                int lateDays = (loans[i].returnDate - loans[i].dueDate) / (24 * 60 * 60);
                int fine = lateDays * FINE_PER_DAY;
                cout << ">>> Tra sach thanh cong!\n";
                cout << "Tien phat: " << fine << " VND\n";
            }
            else {
                cout << ">>> Tra sach dung han, KHONG phat!\n";
            }
            return;
        }
    }
    cout << "Khong tim thay giao dich!\n";
}

void Library::extendLoan() {
    string bookID, memberID;
    cout << "Nhap ma sach: ";
    cin >> bookID;
    cout << "Nhap ma thanh vien: ";
    cin >> memberID;

    for (int i = 0; i < loanCount; i++) {
        if (loans[i].bookID == bookID && loans[i].memberID == memberID && !loans[i].returned) {
            loans[i].dueDate = addDays(loans[i].dueDate, EXTEND_DAYS);
            cout << ">>> Gia han thanh cong!\n";
            return;
        }
    }
    cout << "Khong tim thay giao dich!\n";
}

void Library::reserveBook() {
    if (loanCount >= MAX) {
        cout << "Danh sach day!\n";
        return;
    }

    cout << "Nhap ma sach: ";
    cin >> loans[loanCount].bookID;
    cout << "Nhap ma thanh vien: ";
    cin >> loans[loanCount].memberID;

    loans[loanCount].borrowDate = time(0);
    loans[loanCount].dueDate = time(0); // không mượn nên không có hạn
    loans[loanCount].returned = false;
    loans[loanCount].reserved = true;

    loanCount++;
    cout << ">>> Dat truoc thanh cong!\n";
}

void Library::checkFines() {
    cout << "\n=== DANH SACH MUON QUA HAN ===\n";
    for (int i = 0; i < loanCount; i++) {
        if (!loans[i].returned && time(0) > loans[i].dueDate) {
            int lateDays = (time(0) - loans[i].dueDate) / (24 * 60 * 60);
            int fine = lateDays * FINE_PER_DAY;
            cout << "Sach: " << loans[i].bookID
                << " | TV: " << loans[i].memberID
                << " | Phat: " << fine << " VND\n";
        }
    }
}

void Library::showAll() {
    cout << "\n=== DANH SACH MUON ===\n";
    for (int i = 0; i < loanCount; i++) {
        cout << i + 1 << ". Sach: " << loans[i].bookID
            << " | TV: " << loans[i].memberID
            << " | Da tra: " << (loans[i].returned ? "YES" : "NO")
            << " | Dat truoc: " << (loans[i].reserved ? "YES" : "NO")
            << endl;
    }
}
