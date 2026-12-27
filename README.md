# Simple POP3 Server & Client

Đồ án môn Lập trình Hệ thống Mạng: cài đặt máy chủ và máy khách giao thức **POP3** đơn giản bằng C++ (sử dụng WinSock trên Windows / POSIX sockets trên Linux).

---

## Cấu trúc thư mục

```text
pop3/
├── client/
│   ├── ClientManager.h
│   ├── ClientManager.cpp
│   ├── Pop3Client.h
│   ├── Pop3Client.cpp
│   ├── Pop3ClientCli.h
│   ├── Pop3ClientCli.cpp
│   ├── main.cpp
│   ├── Makefile
│   └── readme
│
├── common/                         # Thư viện dùng chung
│   ├── cli/
│   │   ├── cli.h
│   │   └── cli.cpp
│   ├── client/
│   │   ├── tcpclient.h
│   │   └── tcpclient.cpp
│   ├── server/
│   │   ├── serverconfig.h
│   │   ├── serverconfig.cpp
│   │   ├── session.h
│   │   ├── session.cpp
│   │   ├── tcpserver.h
│   │   ├── tcpserver.cpp
│   │   ├── tcpserversocket.h
│   │   └── tcpserversocket.cpp
│   ├── socket.h
│   ├── socket.cpp
│   ├── tcpsocket.h
│   └── tcpsocket.cpp
│
├── server/
│   ├── MailBoxManager.h
│   ├── MailBoxManager.cpp
│   ├── Pop3ServerCli.h
│   ├── Pop3ServerCli.cpp
│   ├── Pop3ServerConfig.h
│   ├── Pop3ServerConfig.cpp
│   ├── Pop3ServerTcp.h
│   ├── Pop3ServerTcp.cpp
│   ├── Pop3Session.h
│   ├── Pop3Session.cpp
│   ├── main.cpp
│   ├── Makefile
│   └── readme
│
└── data/
    ├── accounts/
    │   └── accounts.conf           # Danh sách tài khoản (username=password)
    └── storage/                    # Thư mục lưu trữ các mail mẫu
        ├── mail 1
        ├── mail 2
        └── mail 3
```

---

## Biên dịch

### 1. Biên dịch Server

#### Cách 1: Dùng `Makefile` (khuyên dùng)
Di chuyển vào thư mục `server/` và chạy:

- **Windows (MinGW):**
  ```powershell
  cd server
  mingw32-make
  ```
- **Linux / macOS:**
  ```bash
  cd server
  make
  ```

File thực thi `pop3_server.exe` (Windows) hoặc `pop3_server` (Linux/macOS) sẽ được tạo ở thư mục gốc `pop3/`.

#### Cách 2: Dùng `g++` trực tiếp (PowerShell)
```powershell
g++ -std=c++14 -g -Wall `
  common/socket.cpp `
  common/tcpsocket.cpp `
  common/cli/cli.cpp `
  common/server/tcpserversocket.cpp `
  common/server/serverconfig.cpp `
  common/server/tcpserver.cpp `
  common/server/session.cpp `
  server/MailBoxManager.cpp `
  server/Pop3ServerConfig.cpp `
  server/Pop3Session.cpp `
  server/Pop3ServerTcp.cpp `
  server/Pop3ServerCli.cpp `
  server/main.cpp `
  -Icommon -Icommon/cli -Icommon/server -Iserver `
  -lws2_32 `
  -o pop3_server.exe
```

### 2. Biên dịch Client

#### Cách 1: Dùng `Makefile` (khuyên dùng)
Di chuyển vào thư mục `client/` và chạy:

- **Windows (MinGW):**
  ```powershell
  cd client
  mingw32-make
  ```
- **Linux / macOS:**
  ```bash
  cd client
  make
  ```

File thực thi `pop3_client.exe` (Windows) hoặc `pop3_client` (Linux/macOS) sẽ được tạo ở thư mục gốc `pop3/`.

#### Cách 2: Dùng `g++` trực tiếp (PowerShell)

```powershell
g++ -std=c++14 `
  common/socket.cpp `
  common/tcpsocket.cpp `
  common/cli/cli.cpp `
  common/client/tcpclient.cpp `
  client/ClientManager.cpp `
  client/Pop3Client.cpp `
  client/Pop3ClientCli.cpp `
  client/main.cpp `
  -Icommon -Icommon/cli -Icommon/client -Iclient `
  -lws2_32 `
  -o pop3_client.exe
```

---

## Cấu hình tài khoản

Các tài khoản đăng nhập được lưu trong `data/accounts/accounts.conf` theo định dạng `username=password`:

```ini
an=123456
binh=abc123
teacher=nuce2026
```

---

## Hướng dẫn sử dụng

### Server (`./pop3_server.exe`)
Mặc định server lắng nghe tại **TCP port 21**. Các lệnh CLI hỗ trợ:

| Lệnh | Mô tả |
| :--- | :--- |
| `start` | Khởi động POP3 Server trên cổng 21 |
| `stop` | Dừng POP3 Server |
| `restart` | Khởi động lại POP3 Server |
| `status` | Kiểm tra trạng thái hoạt động của Server |
| `help` | Hiển thị danh sách lệnh |

### Client (`./pop3_client.exe`)
Các lệnh CLI hỗ trợ:

| Lệnh | Mô tả |
| :--- | :--- |
| `login <IP> <user> <pass>` | Kết nối và đăng nhập vào máy chủ POP3 |
| `get` | Lấy danh sách thư chưa đọc |
| `read <id>` | Đọc nội dung thư theo ID |
| `quit` | Đóng kết nối và thoát chương trình |
| `help` | Hiển thị danh sách lệnh |

### Kiểm tra nhanh bằng Netcat
Có thể dùng `netcat` để kết nối trực tiếp tới server và gửi các lệnh POP3 (`USER`, `PASS`, `LIST`, `RETR`, `QUIT`):

```bash
nc -C 127.0.0.1 21
```
