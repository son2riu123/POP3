#ifndef POP3CLISERVER_H_INCLUDED 
#define POP3CLISERVER_H_INCLUDED

#include "cli/cli.h"
#include "Pop3ServerTcp.h"
#ifdef _WIN32
#include <windows.h>
#endif // _WIN32

class POP3ServerCLI : public CmdLineInterface
{
private:
    
public:
    POP3ServerCLI();
    ~POP3ServerCLI();

private:
    POP3PServerTCP* pop3;
protected:
    virtual void initCmd();
private:
    void doStart(string cmd_argv[], int cmd_argc);
    void doStop(string cmd_argv[], int cmd_argc);
    // void doStatus(string cmd_argv[], int cmd_argc);
    // void doRestart(string cmd_argv[], int cmd_argc);
    // void doHelp(string cmd_argv[], int cmd_argc);
};

#endif