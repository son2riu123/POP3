#ifndef POP3_CLIENT_H_
#define POP3_CLIENT_H_

#include "tcpclient.h"
#include <vector>
#include <string>

using namespace std;

const unsigned short DEFAULT_POP3_PORT = 21;

const string CMD_USER = "USER";
const string CMD_PASS = "PASS";
const string CMD_LIST = "LIST";
const string CMD_RETR = "RETR";
const string CMD_DELE = "DELE";
const string CMD_QUIT = "QUIT";

const string POP3_OK         = "+OK";
const string POP3_ERR        = "-ERR";
const string POP3_CRLF       = "\r\n";
const string POP3_TERMINATOR = ".";

struct EmailMeta {
    int id;
    int size;
    string subject;
};

class POP3Client : public TcpClient
{
private:
    string lastResponse;

public:
    POP3Client();
    ~POP3Client();

    bool openSession(const string& serverHost, unsigned short port = DEFAULT_POP3_PORT);
    bool login(const string& username, const string& password);
    bool fetchMailList(vector<EmailMeta>& outList);
    bool fetchMailContent(int mailId, string& rawContent);
    bool deleteMail(int mailId);
    bool quitSession();

    const string& getLastResponse() const { return lastResponse; }

private:
    // Doc 1 dong phan hoi: tra ve 1 neu +OK, 0 neu -ERR, -1 neu loi mang
    int readResponse(string& line);
    // Gui 1 lenh (tu them CRLF), doc phan hoi va tra ve 1 / 0 / -1
    int sendCommand(const string& cmd, string& line);
};

#endif // POP3_CLIENT_H_
