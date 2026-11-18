#include "Pop3ClientCli.h"
#include "socket.h"

int main()
{
    Socket::startUp();
    POP3ClientCLI cli;
    cli.run();
    Socket::cleanUp();
    return 0;
}
