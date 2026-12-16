#ifndef POP3CLIENTCLI_H_INCLUDED
#define POP3CLIENTCLI_H_INCLUDED

#include "cli/cli.h"
#include "Pop3Client.h"
#include <string>
#include <set>
#include <fstream>

class POP3ClientCLI : public CmdLineInterface
{
public:
    POP3ClientCLI();
    virtual ~POP3ClientCLI();

protected:
    virtual void initCmd();

private:
    POP3Client client;
    std::string serverIp;
    std::string username;
    std::set<int> readCache;
    std::string cacheFileName;

    void loadReadCache();
    void saveReadCache(int mailId);
    std::string getCacheFileName(const std::string& ip, const std::string& user);

    void doLogin(string cmd_argv[], int cmd_argc);
    void doGet(string cmd_argv[], int cmd_argc);
    void doRead(string cmd_argv[], int cmd_argc);
    void doQuit(string cmd_argv[], int cmd_argc);
    void doHelp(string cmd_argv[], int cmd_argc);
};

#endif // POP3CLIENTCLI_H_INCLUDED
