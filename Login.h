#pragma once
#include <iostream>
using namespace std;

class Login
{
protected:
	string username;
	string password;
	bool isLocked;
public:
	Login(string u = "", string p = "");
	virtual ~Login();
	void resetPassword(string newPass);
	void lock();
	void unlock();
	bool checkLogin(string u, string p);
	string getUsername()const;
	bool getStatus()const;
};

