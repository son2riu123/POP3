#include <iostream>
#include <iomanip>
#include "Pop3ClientCli.h"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

POP3ClientCLI::POP3ClientCLI() : CmdLineInterface("client> ")
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    cout << "Simple POP3 Client v1.0" << endl;
    initCmd();
}

POP3ClientCLI::~POP3ClientCLI()
{
    manager.disconnect();
}

void POP3ClientCLI::initCmd()
{
    addCmd("login", CLI_CAST(&POP3ClientCLI::doLogin));
    addCmd("get",   CLI_CAST(&POP3ClientCLI::doGet));
    addCmd("read",  CLI_CAST(&POP3ClientCLI::doRead));
    addCmd("dele",  CLI_CAST(&POP3ClientCLI::doDele));
    addCmd("quit",  CLI_CAST(&POP3ClientCLI::doQuit));
    addCmd("help",  CLI_CAST(&POP3ClientCLI::doHelp));
}

bool POP3ClientCLI::checkConnected()
{
    if (!manager.isLoggedIn())
    {
        cout << "[Loi] Ban chua dang nhap. Hay dung: login <IP> <user> <pass>" << endl;
        return false;
    }
    return true;
}

void POP3ClientCLI::doLogin(string cmd_argv[], int cmd_argc)
{
    if (cmd_argc != 4 && cmd_argc != 5)
    {
        cout << "[Cu phap] login <IP> <username> <password>" << endl;
        cout << "  Vi du : login 127.0.0.1 an 123456" << endl;
        return;
    }

    string ip = cmd_argv[1];
    int port = DEFAULT_POP3_PORT;
    string user, pass;

    if (cmd_argc == 4)
    {
        user = cmd_argv[2];
        pass = cmd_argv[3];
    }
    else
    {
        try
        {
            port = stoi(cmd_argv[2]);
        }
        catch (...)
        {
            cout << "[Loi] Port khong hop le." << endl;
            return;
        }
        user = cmd_argv[3];
        pass = cmd_argv[4];
    }

    cout << "[*] Dang ket noi toi " << ip << ":" << port << " va dang nhap user '" << user << "'..." << endl;
    if (manager.login(ip, port, user, pass))
    {
        cout << "[OK] Dang nhap thanh cong! Hop thu cua '" << user << "' da san sang." << endl;
        cout << "[*] Go 'get' de kiem tra cac thu chua doc." << endl;
    }
    else
    {
        cout << "[Loi] Dang nhap that bai: " << manager.getLastError() << endl;
    }
}

void POP3ClientCLI::doGet(string cmd_argv[], int cmd_argc)
{
    if (!checkConnected())
        return;

    vector<EmailMeta> unreadMails = manager.getUnreadMails();
    cout << "==================================================" << endl;
    cout << " DANH SACH THU CHUA DOC (User: " << manager.getCurrentUser() << ")" << endl;
    cout << "==================================================" << endl;

    if (unreadMails.empty())
    {
        cout << "  (Khong co thu moi nao chua doc)" << endl;
    }
    else
    {
        cout << left << setw(10) << "ID" << setw(12) << "Size" << "Tieu de" << endl;
        cout << "--------------------------------------------------" << endl;
        for (const auto& m : unreadMails)
        {
            cout << left << setw(10) << m.id << setw(12) << m.size << m.subject << endl;
        }
        cout << "--------------------------------------------------" << endl;
        cout << "[*] Tong so thu chua doc: " << unreadMails.size() << endl;
        cout << "[*] Dung lenh 'read <id>' de doc noi dung thu." << endl;
    }
    cout << "==================================================" << endl;
}

void POP3ClientCLI::doRead(string cmd_argv[], int cmd_argc)
{
    if (!checkConnected())
        return;

    if (cmd_argc < 2)
    {
        cout << "[Cu phap] read <mail_id>" << endl;
        cout << "  Vi du : read 1" << endl;
        return;
    }

    try
    {
        int mailId = stoi(cmd_argv[1]);
        string content;
        if (manager.readMail(mailId, content))
        {
            cout << "==================================================" << endl;
            cout << " NOI DUNG THU #" << mailId << endl;
            cout << "==================================================" << endl;
            cout << content << endl;
            cout << "==================================================" << endl;
            cout << "[*] Da danh dau thu #" << mailId << " la da doc." << endl;
        }
        else
        {
            cout << "[Loi] Khong the doc thu #" << mailId << ": " << manager.getLastError() << endl;
        }
    }
    catch (...)
    {
        cout << "[Loi] Ma ID phai la mot so nguyen hop le." << endl;
    }
}

void POP3ClientCLI::doDele(string cmd_argv[], int cmd_argc)
{
    if (!checkConnected())
        return;

    if (cmd_argc < 2)
    {
        cout << "[Cu phap] dele <mail_id>" << endl;
        cout << "  Vi du : dele 1" << endl;
        return;
    }

    try
    {
        int mailId = stoi(cmd_argv[1]);
        if (manager.deleteMail(mailId))
        {
            cout << "[OK] Da danh dau xoa thu #" << mailId << " tren server (se xoa that khi server stop)." << endl;
        }
        else
        {
            cout << "[Loi] Khong the xoa thu #" << mailId << ": " << manager.getLastError() << endl;
        }
    }
    catch (...)
    {
        cout << "[Loi] Ma ID phai la mot so nguyen hop le." << endl;
    }
}

void POP3ClientCLI::doQuit(string cmd_argv[], int cmd_argc)
{
    manager.disconnect();
    cout << "Da thoat chuong trinh client." << endl;
    exit(0);
}

void POP3ClientCLI::doHelp(string cmd_argv[], int cmd_argc)
{
    cout << " Cac lenh CLI cua POP3 Client:" << endl;
    cout << "  login <IP> <user> <pass>  : Dang nhap vao may chu POP3 (cong 21)" << endl;
    cout << "  get                       : Lay danh sach cac thu CHUA DOC" << endl;
    cout << "  read <id>                 : Doc noi dung thu theo ID va danh dau da doc" << endl;
    cout << "  dele <id>                 : Danh dau xoa thu theo ID tren server" << endl;
    cout << "  quit                      : Thoat chuong trinh va dong ket noi" << endl;
    cout << "  help                      : Hien thi tro giup nay" << endl;
}
