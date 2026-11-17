#include <iostream>
#include "Pop3ServerTcp.h"

POP3PServerTCP::POP3PServerTCP(unsigned short port) : TCPServer(port) {
    // constructor
}

POP3PServerTCP::~POP3PServerTCP(){
     if (this->conf != nullptr) {
        delete this->conf;
        this->conf = nullptr;
    }
}

// 2. configServer đặt ở đây:
bool POP3PServerTCP::configServer() {
    return true;
}


void POP3PServerTCP::startNewSession(TcpSocket slave) {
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

int POP3PServerTCP::doEcho(TcpSocket &slave) {   // test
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