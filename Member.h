#pragma once
#include <string>
using namespace std;

class Member {
    protected:
    string memberID;
    string fullName;
    string username;
    string password;
    string email;
    string phoneNumber;
    bool isActive;
    string role;  // Member, Admin, Librarian

public:
    Member();
    Member(string memberID, string fullName, string username, string password, string email, string phoneNumber, bool isActive, string role);

    // Setters
    void setMemberID(const string&);
    void setFullName(const string&);
    void setUsername(const string&);
    void setPassword(const string&);
    void setEmail(const string&);
    void setPhoneNumber(const string&);
    void setIsActive(bool);
    void setRole(const string&);

    // Getters
    string getMemberID() const;
    string getFullName() const;
    string getUsername() const;
    string getPassword() const;
    string getEmail() const;
    string getPhoneNumber() const;
    bool getIsActive() const;
    string getRole() const;

    void printInfo() const;
};
