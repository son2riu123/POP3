#ifndef POP3_SESSION_H_
#define POP3_SESSION_H_

#include "session.h"
#include "Pop3ServerConfig.h"
#include "MailBoxManager.h"
#include "../common/protocol.h"

// Trang thai cua phien
#define STATE_INIT   0   // vua ket noi, chua dang nhap
#define STATE_USER   1   // da nhan USER hop le, cho PASS
#define STATE_AUTH   2   // da dang nhap thanh cong

// Ten cac lenh cua giao thuc
#define CMD_USER  "USER"
#define CMD_PASS  "PASS"
#define CMD_LIST  "LIST"
#define CMD_FIND  "RETR"
#define CMD_QUIT  "QUIT"

class POP3Session : public Session {
private:
    int state;
    string response;
    string username;
    // SessionState state;
    MailboxManager* mailbox;
    void reset();
    void sendResponse(const string& line);      // gui 1 dong, tu them CRLF

    POP3ServerConfig* getServerConfig() {
        return (POP3ServerConfig*)conf;
    }

public:
    
    POP3Session(const TcpSocket& slave, ServerConfig* conf);
    POP3Session(const TcpSocket& slave, ServerConfig* conf, MailboxManager* mb);
    virtual ~POP3Session();

    void doUser(string cmd_argv[], int cmd_argc);
    void doPass(string cmd_argv[], int cmd_argc);
    void doList(string cmd_argv[], int cmd_argc);
    void doRetr(string cmd_argv[], int cmd_argc);
    void doQuit(string cmd_argv[], int cmd_argc);
    void doUnknown(string cmd_argv[], int cmd_argc) override;
};

#endif // POP3_SESSION_H_