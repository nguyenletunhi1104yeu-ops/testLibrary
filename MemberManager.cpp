#include "MemberManager.h"
#include <iostream>
using namespace std;

void MemberManager::addMember(const Member& newMember) {
    members.push_back(newMember);
    cout << "? Member added successfully!\n";
}

bool MemberManager::updateMember(const string& id, const Member& updatedMember) {
    for (auto& m : members) {
        if (m.getMemberID() == id) {
            m = updatedMember;
            cout << "? Member updated successfully!\n";
            return true;
        }
    }
    cout << "? Member not found!\n";
    return false;
}

bool MemberManager::deleteMember(const string& id) {
    for (auto it = members.begin(); it != members.end(); ++it) {
        if (it->getMemberID() == id) {
            members.erase(it);
            cout << "? Member deleted successfully!\n";
            return true;
        }
    }
    cout << "? Member not found!\n";
    return false;
}

Member* MemberManager::findMemberByID(const string& id) {
    for (auto& m : members) {
        if (m.getMemberID() == id) {
            return &m;
        }
    }
    return nullptr;
}

void MemberManager::listAllMembers() const {
    if (members.empty()) {
        cout << "No members found.\n";
        return;
    }

    cout << "=== Member List ===\n";
    for (const auto& m : members) {
        m.printInfo();
    }
}

bool MemberManager::login(const string& username, const string& password) {
    for (auto& m : members) {
        if (m.getUsername() == username && m.getPassword() == password) {
            return true;
        }
    }
    return false;
}
