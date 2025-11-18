#pragma once
#include <string>
#include <sqlext.h>
#include "Member.h"
using namespace std;

class MemberDatabase {
private:
    SQLHENV hEnv;
    SQLHDBC hDbc;
    string dsn;

public:
    MemberDatabase(const string& dsn = "LibraryDB");
    bool connect();
    void disconnect();

    bool insertMember(const Member& member);
    bool updateMember(const Member& member);
    bool deleteMember(const string& id);
    bool findMember(const string& id, Member& member);
};
