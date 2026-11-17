#include "Pop3ServerCli.h"
#include "socket.h"

int main()
{
    // Bước 1: Khởi động WinSock
    Socket::startUp();

    // Bước 2: Tạo đối tượng ServerCLI và cho nó chạy
    POP3ServerCLI cli;
    cli.run();

    // Bước 3: Dọn dẹp WinSock trước khi return
    Socket::cleanUp();
    return 0;
}