#ifndef POP3SERVERTCP_H_INCLUDED
#define POP3SERVERTCP_H_INCLUDED

#include <cstdint>      // thu vien dung uint8_t nhung khong include <cstdint>
#include "server/tcpserver.h"
#include "Pop3Session.h"
#include "Pop3ServerConfig.h"
#include "MailBoxManager.h"


class POP3ServerTCP : public TCPServer
{
public:
    POP3ServerTCP(unsigned short port = 21);
    ~POP3ServerTCP();
    bool configServer();
    bool loadServerConfig(const string& confFileName);
    void startNewSession(TcpSocket slave);    
    void initCmd();
    void stop(); // override this
    
private:
    POP3ServerConfig* getServerConfig() { return (POP3ServerConfig*)conf; }
    //ham xu ly 
    int readCmd(TcpSocket& slave, string& cmdLine);
    unsigned short parseCmd(const string& cmdLine, string cmd_argv[], int& cmd_argc); 
 
    void doList(TcpSocket& slave, string cmd_argv[], int cmd_argc);
    bool connected = false;
    
private:
    MailboxManager mailboxManager; // Add this
};

#endif