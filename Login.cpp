#include "Login.h"
Login::Login(string u , string p ) {
	username = u;
	password = p;
	isLocked = false;
}
Login::~Login() {

}
void Login::resetPassword(string newPass) {
	password = newPass;
	cout << "Password has been reset succesfully." << endl;
}
void Login::lock() {
	isLocked = true;
}
void Login::unlock() {
	isLocked = false;
}
bool Login::checkLogin(string u, string p) {
    if (isLocked == true) { // kiểm tra trạng thái khóa
        cout << "Account is locked. Please contact admin.\n";
        return false;
    }

    if (u == username && p == password) { // kiểm tra thông tin
        cout << "Login successful. Welcome, " << username << "!\n";
        return true;
    }
    else {
        cout << "Incorrect username or password.\n";
        return false;
    }
}
string Login::getUsername()const {//đảm bảo khômg thay đổi dữ liệu 
    return username;
}
bool Login::getStatus()const {
    return isLocked;
}
