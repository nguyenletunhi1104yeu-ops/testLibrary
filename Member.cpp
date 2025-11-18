#include "Member.h"
#include <iostream>
using namespace std;

Member::Member() : isActive(true), role("Member") {}

Member::Member(string memberID, string fullName, string username, string password, string email, string phoneNumber, bool isActive, string role)
    : memberID(memberID), fullName(fullName), username(username), password(password), email(email), phoneNumber(phoneNumber), isActive(isActive), role(role) {
}

// Setters
void Member::setMemberID(const string& id) { memberID = id; }
void Member::setFullName(const string& name) { fullName = name; }
void Member::setUsername(const string& username) { this->username = username; }
void Member::setPassword(const string& password) { this->password = password; }
void Member::setEmail(const string& email) { this->email = email; }
void Member::setPhoneNumber(const string& phone) { phoneNumber = phone; }
void Member::setIsActive(bool active) { isActive = active; }
void Member::setRole(const string& role) { this->role = role; }

// Getters
string Member::getMemberID() const { return memberID; }
string Member::getFullName() const { return fullName; }
string Member::getUsername() const { return username; }
string Member::getPassword() const { return password; }
string Member::getEmail() const { return email; }
string Member::getPhoneNumber() const { return phoneNumber; }
bool Member::getIsActive() const { return isActive; }
string Member::getRole() const { return role; }

void Member::printInfo() const {
    cout << "Member ID: " << memberID << "\n";
    cout << "Full Name: " << fullName << "\n";
    cout << "Username: " << username << "\n";
    cout << "Email: " << email << "\n";
    cout << "Phone: " << phoneNumber << "\n";
    cout << "Role: " << role << "\n";
    cout << "Active: " << (isActive ? "Yes" : "No") << "\n";
}
