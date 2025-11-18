#include <iostream>
#include "Login.h"
#include "EmployeeManager.h"
#include "Employee.h"
#include "MemberManager.h"
#include "BookManager.h"
#include "LibraryManager.h"
#include"Member.h"
#include "main.h"

using namespace std;

// Tài khoản mẫu
Login memberAcc("member", "1234");
Login employeeAcc("employee", "abcd");

int main() {
    // Khởi tạo các đối tượng
    EmployeeManager employeeManager("LibraryDB");
    MemberManager memberManager;
    BookManager bookManager("LibraryDB");
    LibraryManager libraryManager("LibraryDB");

    int choice;
    do {
        system("cls");
        cout << "========= LIBRARY SYSTEM =========\n";
        cout << "1. Guest (View Books)\n";
        cout << "2. Member Login\n";
        cout << "3. Employee Login\n";
        cout << "4. Exit\n";
        cout << "==================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        system("cls");

        switch (choice) {
        case 1: { // Guest
            cout << "👤 You are a guest.\n";
            bookManager.showAllBooksUI();
            system("pause");
            break;
        }

        case 2: { // Member Login
            string u, p;
            cout << "Member Login\nUsername: ";
            cin >> u;
            cout << "Password: ";
            cin >> p;

            if (memberAcc.checkLogin(u, p)) {
                cout << "📚 Welcome member!\n";
                // Menu member
                libraryManager.showAllLoans();
            }
            else {
                cout << "❌ Incorrect login details.\n";
            }
            system("pause");
            break;
        }

        case 3: { // Employee Login
            string u, p;
            cout << "Employee Login\nUsername: ";
            cin >> u;
            cout << "Password: ";
            cin >> p;

            if (!employeeAcc.checkLogin(u, p)) {
                cout << "❌ Incorrect login details.\n";
                system("pause");
                break;
            }

            cout << "\nWelcome employee!\n";
            system("pause");

            int empMenu;
            do {
                system("cls");
                cout << "===== EMPLOYEE MENU =====\n";
                cout << "1. Manage Employees\n";
                cout << "2. Manage Books\n";
                cout << "3. Manage Loans\n";
                cout << "4. Exit\n";
                cout << "=========================\n";
                cout << "Enter choice: ";
                cin >> empMenu;

                // Employee Menu
                if (empMenu == 1) {
                    int subChoice;
                    do {
                        system("cls");
                        cout << "===== EMPLOYEE MANAGEMENT =====\n";
                        cout << "1. Add Member\n";
                        cout << "2. Update Member\n";
                        cout << "3. Delete Member\n";
                        cout << "4. Find Member\n";
                        cout << "5. View All Members\n";
                        cout << "6. Back\n";
                        cout << "==============================\n";
                        cout << "Enter choice: ";
                        cin >> subChoice;

                        system("cls");

                        if (subChoice == 1) {
                            // Add new member
                            string id, fullName, username, password, email, phone;
                            bool isActive;
                            string role;

                            cout << "Enter Member ID: ";
                            cin >> id;
                            cout << "Full Name: ";
                            cin.ignore();
                            getline(cin, fullName);
                            cout << "Username: ";
                            cin >> username;
                            cout << "Password: ";
                            cin >> password;
                            cout << "Email: ";
                            cin >> email;
                            cout << "Phone Number: ";
                            cin >> phone;
                            cout << "Is Active (1 for Yes, 0 for No): ";
                            cin >> isActive;
                            cout << "Role (Member/Admin): ";
                            cin >> role;

                            Member newMember(id, fullName, username, password, email, phone, isActive, role);
                            memberManager.addMember(newMember);
                            system("pause");

                        }
                        else if (subChoice == 2) {
                            // Update member
                            string id;
                            cout << "Enter Member ID to update: ";
                            cin >> id;

                            Member updatedMember;
                            cout << "Enter new Full Name: ";
                            cin.ignore();
                            getline(cin, updatedMember.fullName);
                            cout << "Enter new Email: ";
                            cin >> updatedMember.email ;
                            cout << "Enter new Phone: ";
                            cin >> updatedMember.phoneNumber;

                            if (memberManager.updateMember(id, updatedMember)) {
                                cout << "Updated successfully!\n";
                            }
                            else {
                                cout << "Member not found!\n";
                            }
                            system("pause");
                        }
                        else if (subChoice == 3) {
                            // Delete member
                            string id;
                            cout << "Enter Member ID to delete: ";
                            cin >> id;

                            if (memberManager.deleteMember(id)) {
                                cout << "Member deleted!\n";
                            }
                            else {
                                cout << "Member not found!\n";
                            }
                            system("pause");
                        }
                        else if (subChoice == 4) {
                            // Find member by ID
                            string id;
                            cout << "Enter Member ID to find: ";
                            cin >> id;

                            Member* member = memberManager.findMemberByID(id);
                            if (member) {
                                member->printInfo();
                            }
                            else {
                                cout << "Member not found!\n";
                            }
                            system("pause");
                        }
                        else if (subChoice == 5) {
                            // View all members
                            memberManager.listAllMembers();
                            system("pause");
                        }

                    } while (subChoice != 6);
                }

                // Books and Loans Management
                if (empMenu == 2) {
                    bookManager.showAllBooksUI();
                }
                else if (empMenu == 3) {
                    libraryManager.showAllLoans();
                }

            } while (empMenu != 4);

            break;
        }

        case 4:
            cout << "Exiting system...\n";
            break;

        default:
            cout << "Invalid choice!\n";
            system("pause");
        }

    } while (choice != 4);

    return 0;
}
