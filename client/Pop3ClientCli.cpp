#include <iostream>
#include <iomanip>
#include "Pop3ClientCli.h"

using namespace std;

POP3ClientCLI::POP3ClientCLI() : CmdLineInterface("client> ")
{
    cout << "Simple POP3 Client v1.0" << endl;
    manager = nullptr;
    initCmd();
}

POP3ClientCLI::~POP3ClientCLI()
{
}

void POP3ClientCLI::initCmd()
{
    addCmd("login", CLI_CAST(&POP3ClientCLI::doLogin));
    addCmd("get",   CLI_CAST(&POP3ClientCLI::doGet));
    addCmd("read",  CLI_CAST(&POP3ClientCLI::doRead));
    addCmd("quit",  CLI_CAST(&POP3ClientCLI::doQuit));
    addCmd("help",  CLI_CAST(&POP3ClientCLI::doHelp));
}

void POP3ClientCLI::doLogin(string cmd_argv[], int cmd_argc)
{
    if (cmd_argc == 4)
    {
        string ip = cmd_argv[1];
        string user = cmd_argv[2];
        string pass = cmd_argv[3];
        cout << "[*] Dang ket noi toi " << ip << ":21 va dang nhap user '" << user << "'..." << endl;
        // Se ket noi qua manager o buoc tiep theo
    }
    else if (cmd_argc == 5)
    {
        string ip = cmd_argv[1];
        string port = cmd_argv[2];
        string user = cmd_argv[3];
        string pass = cmd_argv[4];
        cout << "[*] Dang ket noi toi " << ip << ":" << port << " va dang nhap user '" << user << "'..." << endl;
        // Se ket noi qua manager o buoc tiep theo
    }
    else
    {
        cout << "[Cu phap] login <IP> <username> <password>" << endl;
        cout << "  Vi du : login 127.0.0.1 huceoi 123456" << endl;
    }
}

void POP3ClientCLI::doGet(string cmd_argv[], int cmd_argc)
{
    cout << "[*] Dang lay danh sach thu chua doc tu server..." << endl;
    // Se goi manager->getUnreadMails() o buoc tiep theo
}

void POP3ClientCLI::doRead(string cmd_argv[], int cmd_argc)
{
    if (cmd_argc < 2)
    {
        cout << "[Cu phap] read <mail_id>" << endl;
        cout << "  Vi du : read 1" << endl;
        return;
    }

    string mailId = cmd_argv[1];
    cout << "[*] Dang tai va doc noi dung thu #" << mailId << "..." << endl;
    // Se goi manager->readMail() o buoc tiep theo
}

void POP3ClientCLI::doQuit(string cmd_argv[], int cmd_argc)
{
    cout << "Da thoat chuong trinh client." << endl;
    exit(0);
}

void POP3ClientCLI::doHelp(string cmd_argv[], int cmd_argc)
{
    cout << " Cac lenh CLI cua POP3 Client:" << endl;
    cout << "  login <IP> <user> <pass>  : Dang nhap vao may chu POP3 (cong 21)" << endl;
    cout << "  get                       : Lay danh sach cac thu CHUA DOC" << endl;
    cout << "  read <id>                 : Doc noi dung thu theo ID va danh dau da doc" << endl;
    cout << "  quit                      : Thoat chuong trinh va dong ket noi" << endl;
    cout << "  help                      : Hien thi tro giup nay" << endl;
}
