#include <iostream>
#include "Pop3ServerTcp.h"

POP3ServerTCP::POP3ServerTCP(unsigned short port) : TCPServer(port) {
    // constructor
}

POP3ServerTCP::~POP3ServerTCP(){
     if (this->conf != nullptr) {
        delete this->conf;
        this->conf = nullptr;
    }
}

// 2. configServer đặt ở đây:
bool POP3ServerTCP::configServer() {
    return true;
}


void POP3ServerTCP::startNewSession(TcpSocket slave) {
    int r;
    bool connected = true;
    while (connected) {
        r = doEcho(slave);
        if (r <= 0) {
            connected = false;
        }
    }
    slave.close();
}

int POP3ServerTCP::doEcho(TcpSocket &slave) {   // test
    char buf[256];
    int byte_recv;
    try {
        byte_recv = slave.recv(buf, 256);
        if (byte_recv > 0) {
            slave.send(buf, byte_recv);
        }
    }
    catch (SocketException &e) {
        byte_recv = -1;
    }
    return byte_recv;
}