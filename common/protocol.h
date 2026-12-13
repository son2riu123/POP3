#ifndef POP3_PROTOCOL_H_
#define POP3_PROTOCOL_H_

#include <string>
#include <vector>

using namespace std;

const unsigned short DEFAULT_POP3_PORT = 21;

// Cac lenh chuan giao thuc POP3
const string CMD_USER = "USER";
const string CMD_PASS = "PASS";
const string CMD_LIST = "LIST";
const string CMD_RETR = "RETR";
const string CMD_QUIT = "QUIT";

// Phan hoi chuan POP3
const string POP3_OK  = "+OK";
const string POP3_ERR = "-ERR";
const string POP3_CRLF = "\r\n";
const string POP3_TERMINATOR = ".";

// May trang thai phien lam viec
enum class SessionState {
    AUTHORIZATION, // Trang thai xac thuc (USER, PASS)
    TRANSACTION,   // Trang thai giao dich (LIST, RETR)
    CLOSED         // Trang thai ket thuc phien
};

// Cau truc thong tin co ban cua Email
struct EmailMeta {
    int id;
    int size;
    string subject;
};

// Cau truc noi dung chi tiet cua Email
struct EmailContent {
    int id;
    string from;
    string to;
    string subject;
    string date;
    string body;
    string raw;
};

#endif // POP3_PROTOCOL_H_
