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
    if (client.isConnected())
    {
        client.quitSession();
    }
}

void POP3ClientCLI::initCmd()
{
    addCmd("login", CLI_CAST(&POP3ClientCLI::doLogin));
    addCmd("get",   CLI_CAST(&POP3ClientCLI::doGet));
    addCmd("read",  CLI_CAST(&POP3ClientCLI::doRead));
    addCmd("quit",  CLI_CAST(&POP3ClientCLI::doQuit));
    addCmd("help",  CLI_CAST(&POP3ClientCLI::doHelp));
}

string POP3ClientCLI::getCacheFileName(const string& ip, const string& user)
{
    string safeIp = ip;
    for (char& c : safeIp) if (c == '.' || c == ':') c = '_';
    return "data/read_cache_" + safeIp + "_" + user + ".txt";
}

void POP3ClientCLI::loadReadCache()
{
    readCache.clear();
    ifstream f(cacheFileName);
    int id;
    while (f >> id) {
        readCache.insert(id);
    }
}

void POP3ClientCLI::saveReadCache(int mailId)
{
    if (readCache.find(mailId) != readCache.end()) return; // da co roi
    readCache.insert(mailId);
    ofstream f(cacheFileName, ios::app);
    if (f) {
        f << mailId << "\n";
    }
}

void POP3ClientCLI::doLogin(string cmd_argv[], int cmd_argc)
{
    if (cmd_argc == 4 || cmd_argc == 5)
    {
        string ip = cmd_argv[1];
        unsigned short port = DEFAULT_POP3_PORT;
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
                port = (unsigned short)stoi(cmd_argv[2]);
            }
            catch (...)
            {
                cout << "[Loi] Port khong hop le." << endl;
                return;
            }
            user = cmd_argv[3];
            pass = cmd_argv[4];
        }

        if (client.isConnected())
        {
            client.quitSession();
        }

        cout << "[*] Dang ket noi toi " << ip << ":" << port << " va dang nhap user '" << user << "'..." << endl;
        if (!client.openSession(ip, port))
        {
            cout << "[Loi] Khong the ket noi toi server: " << client.getLastResponse() << endl;
            return;
        }

        if (client.login(user, pass))
        {
            // Luu thong tin de dung cho cache
            serverIp = ip;
            username = user;
            cacheFileName = getCacheFileName(ip, user);
            loadReadCache(); // Tai cache da doc

            cout << "[OK] Dang nhap thanh cong! Hop thu cua '" << user << "' da san sang." << endl;
            cout << "[*] Go 'get' de lay danh sach thu chua doc." << endl;
        }
        else
        {
            cout << "[Loi] Dang nhap that bai: " << client.getLastResponse() << endl;
            client.quitSession();
        }
    }
    else
    {
        cout << "[Cu phap] login <IP> <username> <password>" << endl;
        cout << "  Vi du : login 127.0.0.1 an 123456" << endl;
    }
}

void POP3ClientCLI::doGet(string cmd_argv[], int cmd_argc)
{
    if (!client.isConnected())
    {
        cout << "[Loi] Ban chua ket noi/dang nhap. Hay dung: login <IP> <user> <pass>" << endl;
        return;
    }

    vector<EmailMeta> mailList;
    if (!client.fetchMailList(mailList))
    {
        cout << "[Loi] Khong the lay danh sach thu: " << client.getLastResponse() << endl;
        return;
    }

    // Loc mail chua doc: Unread = ServerList - ReadCache
    vector<EmailMeta> unreadList;
    for (const auto& m : mailList)
    {
        if (readCache.find(m.id) == readCache.end())
        {
            unreadList.push_back(m);
        }
    }

    cout << "==================================================" << endl;
    cout << " DANH SACH THU CHUA DOC" << endl;
    cout << "==================================================" << endl;

    if (unreadList.empty())
    {
        cout << "  (Khong co thu chua doc)" << endl;
    }
    else
    {
        cout << left << setw(10) << "ID" << "Tieu de" << endl;
        cout << "--------------------------------------------------" << endl;
        for (const auto& m : unreadList)
        {
            cout << left << setw(10) << m.id << m.subject << endl;
        }
        cout << "--------------------------------------------------" << endl;
        cout << "[*] Tong so thu chua doc: " << unreadList.size() << " / " << mailList.size() << endl;
        cout << "[*] Dung lenh 'read <id>' de doc noi dung thu." << endl;
    }
    cout << "==================================================" << endl;
}

void POP3ClientCLI::doRead(string cmd_argv[], int cmd_argc)
{
    if (!client.isConnected())
    {
        cout << "[Loi] Ban chua ket noi/dang nhap. Hay dung: login <IP> <user> <pass>" << endl;
        return;
    }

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
        if (client.fetchMailContent(mailId, content))
        {
            cout << "==================================================" << endl;
            cout << " NOI DUNG THU #" << mailId << endl;
            cout << "==================================================" << endl;
            cout << content << endl;
            cout << "==================================================" << endl;

            // Luu vao cache da doc
            saveReadCache(mailId);
            cout << "[*] Da danh dau thu #" << mailId << " la da doc." << endl;
        }
        else
        {
            cout << "[Loi] Khong the doc thu #" << mailId << ": " << client.getLastResponse() << endl;
        }
    }
    catch (...)
    {
        cout << "[Loi] Ma ID phai la mot so nguyen hop le." << endl;
    }
}

void POP3ClientCLI::doQuit(string cmd_argv[], int cmd_argc)
{
    if (client.isConnected())
    {
        client.quitSession();
    }
    cout << "Da thoat chuong trinh client." << endl;
    exit(0);
}

void POP3ClientCLI::doHelp(string cmd_argv[], int cmd_argc)
{
    cout << " Cac lenh CLI cua POP3 Client:" << endl;
    cout << "  login <IP> <user> <pass>  : Dang nhap vao may chu POP3 (cong 21)" << endl;
    cout << "  get                       : Lay danh sach thu tu server" << endl;
    cout << "  read <id>                 : Doc noi dung thu theo ID" << endl;
    cout << "  quit                      : Thoat chuong trinh va dong ket noi" << endl;
    cout << "  help                      : Hien thi tro giup nay" << endl;
}
