#include <iostream>
#include <fstream>
#include <sstream>
#include "Pop3ServerTcp.h"
#include "tcpserver.h"


const char POP3_GREETING[] = "+OK POP3 server ready\r\n";
const char POP3_ACC_FILE_NAME[]  = "data/accounts/accounts.conf";
const char POP3_ACC_FILE_ALT[]   = "../data/accounts/accounts.conf";

POP3ServerTCP::POP3ServerTCP(unsigned short port) : TCPServer(port) {
    // constructor
    initCmd();                    // dang ky cac lenh cua giao thuc
    conf = new POP3ServerConfig();  // doi tuong cau hinh dung chung
    configServer();
}

POP3ServerTCP::~POP3ServerTCP(){
     if (this->conf != nullptr) {
        delete this->conf;
        this->conf = nullptr;
    }
}

// 2. configServer đặt ở đây:
bool POP3ServerTCP::configServer() 
{
    POP3ServerConfig* cfg = getServerConfig();

    if (ifstream(POP3_ACC_FILE_NAME).good())
    {
        cfg->setMailBoxDir("data/storage");
        return cfg->loadAccountsFromFile(POP3_ACC_FILE_NAME);
    }

    cfg->setMailBoxDir("../data/storage");
    return cfg->loadAccountsFromFile(POP3_ACC_FILE_ALT);
}



bool POP3ServerTCP::loadServerConfig(const string& confFileName) {
    return TCPServer::loadServerConfig(confFileName);
}

/*
 *  Dang ky ten lenh <-> ham xu ly trong PhoneSession.
 *  Thu tu addCmd() quyet dinh ID cua lenh (0, 1, 2, ...).
 */
void POP3ServerTCP::initCmd() {
    addCmd(CMD_USER, FUNC_CAST(&POP3Session::doUser));
    addCmd(CMD_PASS, FUNC_CAST(&POP3Session::doPass));
    addCmd(CMD_LIST, FUNC_CAST(&POP3Session::doList));
    addCmd(CMD_RETR, FUNC_CAST(&POP3Session::doRetr));
    addCmd(CMD_QUIT, FUNC_CAST(&POP3Session::doQuit));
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
unsigned short POP3ServerTCP::parseCmd(const string& cmdLine, string cmd_argv[], int& cmd_argc){
    cmd_argc = 0;
    cmd_argv[cmd_argc].clear(); // Xóa chuỗi cmd_argv[0] trước khi sử dụng
    
    istringstream iss(cmdLine);
    string token;
    while (cmd_argc < SERVER_CMD_ARG_NUM && iss >> token)
        cmd_argv[cmd_argc++] = token;
    
    if(cmd_argc > 0 && !cmd_argv[0].empty() )
    {   
        for(int i = 0; i < this->numCmd; i++)
        {
            if(cmd_argv[0] == this->cmdNameList[i])
            {
                return i; // Trả về chỉ số lệnh nếu tìm thấy
            }
        }
    }
    return SERVER_CMD_UNKNOWN;
}


// Moi ket noi moi chay ham nay tren mot thread rieng
// void POP3ServerTCP::startNewSession(TcpSocket slave) {
//     POP3Session* session = new POP3Session(slave, conf);    // chú ý
//     string cmdLine;
//     string cmdArgv[SERVER_CMD_ARG_NUM];
//     int cmdArgc = 0;
//     unsigned short cmdId;
//     int cmdLen;

//     try {
//         slave.send("+OK POP3 server ready\r\n");
//         while (!session->isQuit()) {
//             cmdLen = readCmd(slave, cmdLine);
//             if (cmdLen <= 0) break;
//             cmdId = parseCmd(cmdLine, cmdArgv, cmdArgc);
//             doCmd(session, cmdId, cmdArgv, cmdArgc);
//         }
//         delete session;
//     } catch (SocketException& e) {
//         cerr << "[Session] Ket thuc phien vi ngoai le: " << e.what() << endl;
//         delete session;
//     } catch (...) {
//         delete session;
//     }
// }


void POP3ServerTCP::startNewSession(TcpSocket slave)
{
    POP3Session* session = new POP3Session(slave, conf, &mailboxManager); // chú ý
    string cmdLine;
    string cmdArgv[SERVER_CMD_ARG_NUM];
    int cmdArgc;
    unsigned short cmdId;
    try
    {
        slave.send(POP3_GREETING);
        while (!session->isQuit())
        {
            int cmdLen = readCmd(slave, cmdLine);   // 1. nhan lenh
            if (cmdLen <= 0)                         //    mat ket noi / het thoi gian
                break;
            cmdId = parseCmd(cmdLine, cmdArgv, cmdArgc); // 2. phan tich
            doCmd(session, cmdId, cmdArgv, cmdArgc);     // 3. thuc hien
        }
    }
    catch (SocketException& e)
    {
        cerr << e.what() << endl;
    }
    delete session; // ~Session() dong socket
}

void POP3ServerTCP::stop()
{
    TCPServer::stop();
    mailboxManager.purgeMarkedDeletedMails(getServerConfig()->getMailBoxDir());
}
