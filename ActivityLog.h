#pragma once
#include <iostream>
#include <string>
#include <sqlext.h>
using namespace std;

class ActivityLog {
private:
    SQLHENV hEnv;     // environment handle
    SQLHDBC hDbc;     // database connection handle
    bool isConnected; // trạng thái kết nối

public:
    ActivityLog() : hEnv(SQL_NULL_HENV), hDbc(SQL_NULL_HDBC), isConnected(false) {}

    // ================================
    // KẾT NỐI DSN
    // ================================
    bool connectToAccess(const wstring& dsnName) {
        SQLRETURN ret;

        // Cấp phát ENV
        ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);
        if (!SQL_SUCCEEDED(ret)) return false;

        // Set version ODBC 3
        SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);

        // Cấp phát DBC
        ret = SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);
        if (!SQL_SUCCEEDED(ret)) return false;

        // Chuyển DSN thành wide string
        SQLWCHAR dsn[256];
        wcsncpy_s(dsn, dsnName.c_str(), 255);

        // Kết nối Access qua DSN
        ret = SQLConnectW(
            hDbc,
            dsn, SQL_NTS,
            NULL, 0,
            NULL, 0
        );

        if (SQL_SUCCEEDED(ret)) {
            isConnected = true;
            wcout << L"Đã kết nối Access thành công!\n";
            return true;
        }

        wcout << L"❌ Không thể kết nối Access.\n";
        return false;
    }

    // ================================
    // ĐÓNG KẾT NỐI
    // ================================
    void disconnect() {
        if (isConnected) SQLDisconnect(hDbc);
        if (hDbc) SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
        if (hEnv) SQLFreeHandle(SQL_HANDLE_ENV, hEnv);

        isConnected = false;
    }

    // ================================
    // GHI LOG VÀO BẢNG ACTIVITYLOG
    // ================================
    void writeLog(const string& action) {
        if (!isConnected) {
            cout << "❌ Không thể ghi log: chưa kết nối database.\n";
            return;
        }

        // Lấy thời gian
        time_t now = time(0);
        string timeStr = ctime(&now);
        if (!timeStr.empty() && timeStr.back() == '\n')
            timeStr.pop_back();

        // Chuẩn bị câu SQL (dạng wide string)
        wstring wsql =
            L"INSERT INTO ActivityLog (Action, LogTime) VALUES ('" +
            wstring(action.begin(), action.end()) + L"', '" +
            wstring(timeStr.begin(), timeStr.end()) + L"');";

        SQLHSTMT hStmt;
        SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);

        SQLRETURN ret = SQLExecDirectW(hStmt, (SQLWCHAR*)wsql.c_str(), SQL_NTS);

        if (SQL_SUCCEEDED(ret))
            cout << "✔ Log saved.\n";
        else
            cout << "❌ Failed to save log.\n";

        SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
    }

    // ================================
    // IN LOG TỪ ACCESS
    // ================================
    void displayLog() {
        if (!isConnected) {
            cout << "❌ Không thể đọc log: chưa kết nối database.\n";
            return;
        }

        SQLHSTMT hStmt;
        SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);

        SQLExecDirectW(hStmt, (SQLWCHAR*)L"SELECT Action, LogTime FROM ActivityLog;", SQL_NTS);

        SQLWCHAR action[256], logtime[128];

        cout << "\n==== ACTIVITY LOG ====\n";

        while (SQLFetch(hStmt) == SQL_SUCCESS) {
            SQLGetData(hStmt, 1, SQL_C_WCHAR, action, sizeof(action), NULL);
            SQLGetData(hStmt, 2, SQL_C_WCHAR, logtime, sizeof(logtime), NULL);

            wcout << L"- " << action << L" | " << logtime << endl;
        }

        SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
    }
};
