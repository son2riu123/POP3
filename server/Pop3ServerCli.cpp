#include <iostream>
#include "Pop3ServerCli.h"

using namespace std;

POP3ServerCLI::POP3ServerCLI() : CmdLineInterface("server> ")
{
    cout << "Simple POP3 Server v3.0" << endl;

    pop3 = new POP3PServerTCP(); // 1. Tạo object POP3TCPServer gán vào con trỏ echo
    initCmd();                   // 2. Gọi initCmd()
}

POP3ServerCLI::~POP3ServerCLI()
{

    delete pop3; // ham huy
}

void POP3ServerCLI::initCmd()
{
    addCmd("start", CLI_CAST(&POP3ServerCLI::doStart));
    addCmd("stop", CLI_CAST(&POP3ServerCLI::doStop));
    // addCmd("restart", CLI_CAST(&POP3ServerCLI::doRestart));
    // addCmd("status", CLI_CAST(&POP3ServerCLI::doStatus));
    // addCmd("help", CLI_CAST(&POP3ServerCLI::doHelp));
}

void POP3ServerCLI::doStart(string cmd_argv[], int cmd_argc)
{
    if (pop3->isRunning())
    {
        cout << "POP3 Server dang chay tren cong 21!" << endl;
    }
    else if (pop3->start())
    {
        cout << "[OK] POP3 Server da khoi dong thanh cong tren cong 21 (TCP)." << endl;
    }
    else
    {
        cout << "[ERR] Khoi dong POP3 Server that bai." << endl;
    }
}

void POP3ServerCLI::doStop(string cmd_argv[], int cmd_argc)
{
    if (!pop3->isRunning())
    {
        cout << "[ERR] POP3 Server chua chay! ";
        return;
    }
    pop3->stop();
    cout << "[OK] POP3 Server da tat!" << endl;
}

