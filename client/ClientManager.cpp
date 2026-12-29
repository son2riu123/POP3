#include "ClientManager.h"
#include <fstream>
#include <iostream>

ClientManager::ClientManager()
{
    serverIp = "";
    serverPort = DEFAULT_POP3_PORT;
    username = "";
    authenticated = false;
}

ClientManager::~ClientManager()
{
    disconnect();
}

string ClientManager::getCacheFilePath() const
{
    string safeIp = serverIp;
    for (size_t i = 0; i < safeIp.size(); ++i)
    {
        if (safeIp[i] == '.' || safeIp[i] == ':')
            safeIp[i] = '_';
    }
    return "read_cache_" + safeIp + "_" + username + ".txt";
}

void ClientManager::loadReadCache()
{
    readCache.clear();
    string path = getCacheFilePath();
    ifstream f(path.c_str());
    if (f.is_open())
    {
        int id;
        while (f >> id)
        {
            readCache.insert(id);
        }
        f.close();
    }
}

void ClientManager::saveReadCache()
{
    string path = getCacheFilePath();
    ofstream f(path.c_str());
    if (f.is_open())
    {
        for (int id : readCache)
        {
            f << id << "\n";
        }
        f.close();
    }
    else
    {
        cerr << "[Client] Khong the ghi file luu danh sach mail da doc: " << path << endl;
    }
}

bool ClientManager::login(const string& ip, int port, const string& user, const string& pass)
{
    if (authenticated || client.isConnected())
    {
        disconnect();
    }

    if (!client.openSession(ip, (unsigned short)port))
    {
        return false;
    }

    if (!client.login(user, pass))
    {
        client.quitSession();
        return false;
    }

    serverIp = ip;
    serverPort = port;
    username = user;
    authenticated = true;
    loadReadCache();
    return true;
}

vector<EmailMeta> ClientManager::getUnreadMails()
{
    vector<EmailMeta> unreadList;
    if (!isLoggedIn())
        return unreadList;

    vector<EmailMeta> allMails;
    if (!client.fetchMailList(allMails))
        return unreadList;

    // Loc mail chua doc: Unread = ServerList - ReadCache
    for (const auto& mail : allMails)
    {
        if (readCache.find(mail.id) == readCache.end())
        {
            unreadList.push_back(mail);
        }
    }
    return unreadList;
}

bool ClientManager::readMail(int mailId, string& content)
{
    if (!isLoggedIn())
        return false;

    if (!client.fetchMailContent(mailId, content))
        return false;

    if (readCache.find(mailId) == readCache.end())
    {
        readCache.insert(mailId);
        saveReadCache();
    }
    return true;
}

bool ClientManager::deleteMail(int mailId)
{
    if (!isLoggedIn())
        return false;

    if (!client.deleteMail(mailId))
        return false;

    if (readCache.erase(mailId) > 0)
    {
        saveReadCache();
    }
    return true;
}

void ClientManager::disconnect()
{
    if (authenticated || client.isConnected())
    {
        client.quitSession();
    }
    authenticated = false;
    username = "";
    readCache.clear();
}
