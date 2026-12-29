#ifndef CLIENT_MANAGER_H_
#define CLIENT_MANAGER_H_

#include "Pop3Client.h"
#include <string>
#include <set>
#include <vector>

using namespace std;

class ClientManager
{
private:
    POP3Client client;
    string serverIp;
    int serverPort;
    string username;
    bool authenticated;
    set<int> readCache;

    string getCacheFilePath() const;
    void loadReadCache();
    void saveReadCache();

public:
    ClientManager();
    ~ClientManager();

    bool login(const string& ip, int port, const string& user, const string& pass);
    vector<EmailMeta> getUnreadMails();
    bool readMail(int mailId, string& content);
    bool deleteMail(int mailId);
    void disconnect();

    bool isLoggedIn() { return authenticated && client.isConnected(); }
    string getCurrentUser() const { return username; }
    string getServerIp() const { return serverIp; }
    string getLastError() const { return client.getLastResponse(); }
};

#endif // CLIENT_MANAGER_H_
