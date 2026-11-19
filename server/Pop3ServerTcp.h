#ifndef POP3SERVERTCP_H_INCLUDED
#define POP3SERVERTCP_H_INCLUDED

#include "server/tcpserver.h"

class POP3ServerTCP : public TCPServer
{
public:
    POP3ServerTCP(unsigned short port = 21);
    ~POP3ServerTCP();
    bool configServer();

protected:
    virtual void startNewSession(TcpSocket slave);
    int readCmd(TcpSocket& slave, string& cmdLine);

    int doEcho(TcpSocket &slave); // test kết nối phản hổi

    bool connected = false;
};

#endif