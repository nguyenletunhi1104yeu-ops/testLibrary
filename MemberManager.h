#pragma once
#include <vector>
#include "Member.h"
using namespace std;

class MemberManager {
private:
    vector<Member> members;

public:
    void addMember(const Member& newMember);
    bool updateMember(const string& id, const Member& updatedMember);
    bool deleteMember(const string& id);
    Member* findMemberByID(const string& id);
    void listAllMembers() const;
    bool login(const string& username, const string& password);
};
