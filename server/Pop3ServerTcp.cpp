#include <iostream>
#include "Pop3ServerTcp.h"


const char SMTP_DELIMITER[] = " "; // Ký tự phân cách tham số lệnh
const char EOL[] = "\r\n";         // Ký tự kết thúc dòng (CRLF)
const char BLANK_LINE[] = "\r\n";  // Dòng trống phân cách Header và Body

const char POP3_GREETING[] = "+OK POP3 server ready\r\n";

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


void POP3ServerTCP::startNewSession(TcpSocket slave) 
{
    string cmdLine;
    bool connected = true;
    
    slave.send(POP3_GREETING); // Gửi thông điệp chào mừng tới client

    while (connected)
    {
        cmdLine.clear(); // Nhớ xóa chuỗi trước mỗi lần đọc
        int r = readCmd(slave, cmdLine);

        if (r <= 0)
        {
            cout << "Client disconnected or error!" << endl; // test phản hồi sẽ sửa sau 
            connected = false;
        }
        else
        {
            // IN LỆNH RA MÀN HÌNH SERVER Ở ĐÂY:
            cout << "[CLIENT SAYS]: " << cmdLine << endl;        // test phản hồi sẽ sửa sau 

            // Phản hồi tạm một câu để client không bị treo:
            string reply = "+OK Received: " + cmdLine + "\r\n";    // test phản hồi sẽ sửa sau 
            slave.send(reply.c_str(), reply.length());
        }
    }
    slave.close();
}

int POP3ServerTCP::doEcho(TcpSocket &slave)
{ // test
    char buf[256];
    int byte_recv;
    try
    {
        byte_recv = slave.recv(buf, 256);
        if (byte_recv > 0)
        {
            slave.send(buf, byte_recv);
        }
    }
    catch (SocketException &e)
    {
        byte_recv = -1;
    }
    return byte_recv;
}

//read câu lệnh từ client
int POP3ServerTCP::readCmd(TcpSocket& slave, string& cmdLine)
{
    try
    {
        char cmdBuffer[256];
        int byteRead = slave.recvLine(cmdBuffer,256);  //recvLine() đọc từng byte từ mạng cho tới khi bắt gặp cặp ký tự - hàm recvLine() file tcpsocket.cpp
        if(byteRead >= 2) // loai bo CRLF (\r\n) o cuoi xau chua lenh
        {
            cmdBuffer[byteRead-2] = 0; //Đặt cmdBuffer[byteRead - 2] = 0; nghĩa là cắt bỏ ngay tại vị trí \r. Tất cả phần sau (\r\n) bị bỏ đi.
            cmdLine = cmdBuffer;
        }
        return byteRead;
    }
    catch(SocketException&e )
    {
        cerr << e.what() << endl;
        return -1;
    }
}

// hàm xử lý câu lệnh từ hàm read