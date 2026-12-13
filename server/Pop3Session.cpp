#include <iostream>
#include <cctype>
#include "Pop3Session.h"

POP3Session::POP3Session(const TcpSocket &slave, ServerConfig *conf)
    : Session(slave, conf), mailbox(nullptr)
{
    reset();
}

POP3Session::POP3Session(const TcpSocket &slave, ServerConfig *conf, MailboxManager* mb)
    : Session(slave, conf), mailbox(mb)
{
    reset();
}

POP3Session::~POP3Session()
{}

void POP3Session::reset()
{
    state = STATE_INIT;
    username.clear();
}

void POP3Session::sendResponse(const string &line)
{
    response = line + "\r\n";
    slave.send(response);
}

// Hàm USER
/*
 *  USER <username>
 *    +OK User accepted, password required
 *    -ERR Invalid syntax
 *    -ERR Invalid user
 *    -ERR Already authenticated
 */
// VI DU MAU: may trang thai dang nhap
void POP3Session::doUser(string cmd_argv[], int cmd_argc)
{
    if (cmd_argc != 2)
        sendResponse("-ERR Invalid syntax");
    else if (state == STATE_AUTH)
        sendResponse("-ERR Already authenticated");
    else if (!conf->isValidUser(cmd_argv[1]))
    {
        state = STATE_INIT;
        sendResponse("-ERR Invalid user");
    }
    else
    {
        username = cmd_argv[1];
        state = STATE_USER;
        sendResponse("+OK User accepted, password required");
    }
}

// Hàm PASS
/*
 *  PASS <password>
 *    +OK Mailbox locked and ready
 *    -ERR Authentication failed
 *    -ERR Invalid command syntax
 *    -ERR Bad sequence of commands
 */
void POP3Session::doPass(string cmd_argv[], int cmd_argc)
{
    if (cmd_argc != 2)
    {
        sendResponse("-ERR Invalid command syntax");
        return;
    }
    else
    {
        if (state != STATE_USER)
        {
            sendResponse("-ERR Authentication failed");
        }
        else
        {
            if (conf->authenticate(username, cmd_argv[1]))
            {
                state = STATE_AUTH;
                sendResponse("+OK Mailbox locked and ready");
            }
            else
            {
                reset();
                sendResponse("-ERR Login incorrect");
            }
        }
    }
}

// hàm LIST
void POP3Session::doList(string cmd_argv[], int cmd_argc){
    if (state != STATE_AUTH) {
        sendResponse("-ERR: Vui lòng đăng nhập trước khi thực hiện lệnh này.");
        return;
    }
    vector<EmailMeta> mails = mailbox->getActiveMails(getServerConfig()->getMailBoxDir(), username);
    sendResponse("+OK " + to_string(mails.size()) + " messages");
    for (const auto& mail : mails) {
        sendResponse(to_string(mail.id) + "\t" + mail.subject);
    }
    sendResponse(".");
}

// hàm RETR
void POP3Session::doRetr(string cmd_argv[], int cmd_argc){
    if (state != STATE_AUTH) {
        sendResponse("-ERR: Vui lòng đăng nhập trước khi thực hiện lệnh này.");
        return;
    }
    if (cmd_argc != 2) {
        sendResponse("-ERR Invalid syntax");
        return;
    }
    int id;
    try {
        id = stoi(cmd_argv[1]);
    } catch (...) {
        sendResponse("-ERR Invalid syntax");
        return;
    }
    string raw;
    if (mailbox->getMailRaw(getServerConfig()->getMailBoxDir(), username, id, raw)) {
        string stuffed;
        size_t pos = 0;
        size_t next;
        while ((next = raw.find("\r\n", pos)) != string::npos) {
            string line = raw.substr(pos, next - pos);
            if (!line.empty() && line[0] == '.') stuffed += ".";
            stuffed += line + "\r\n";
            pos = next + 2;
        }
        string last = raw.substr(pos);
        if (!last.empty() && last[0] == '.') stuffed += ".";
        stuffed += last;
        
        sendResponse("+OK " + to_string(raw.size()) + " octets");
        slave.send(stuffed);
        slave.send("\r\n.\r\n");
    } else {
        sendResponse("-ERR: Thư không tồn tại.");
    }
}

//hàm QUIT
void POP3Session::doQuit(string cmd_argv[], int cmd_argc)
{
    sendResponse("+OK Bye");
    quitSession = true;
}

//hàm doUnknown
void POP3Session::doUnknown(string cmd_argv[], int cmd_argc)
{
    sendResponse("-ERR Unknown command");
}
