#ifndef POP3SERVERTCP_H_INCLUDED
#define POP3SERVERTCP_H_INCLUDED

#include "server/tcpserver.h"

class POP3PServerTCP : public TCPServer
{
public:
    POP3PServerTCP(unsigned short port = 21);
    ~POP3PServerTCP();
    bool configServer();

protected:
    virtual void startNewSession(TcpSocket slave);
    int readCmd(TcpSocket& slave, string& cmdLine);

    int doEcho(TcpSocket &slave); // test kết nối phản hổi

    bool connected = false;
};

#endif