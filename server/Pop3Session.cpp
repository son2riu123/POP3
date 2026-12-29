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
    else if (state == STATE_TRAN)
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
                state = STATE_TRAN;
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
    if (state != STATE_TRAN)
    {
        sendResponse("-ERR Vui long dang nhap truoc khi thuc hien lenh nay.");
        return;
    }

    POP3ServerConfig* cfg = getServerConfig();
    if (mailbox == nullptr || cfg == nullptr)
    {
        sendResponse("-ERR Loi cau hinh hoac hop thu tren server.");
        return;
    }

    try
    {
        vector<EmailMeta> mails = mailbox->getActiveMails(cfg->getMailBoxDir(), username);
        sendResponse("+OK " + to_string(mails.size()) + " messages");

        for (const auto& mail : mails)
        {
            string subject = mail.subject.empty() ? "No Subject" : mail.subject;
            sendResponse(to_string(mail.id) + "\t" + to_string(mail.size) + "\t" + subject);
        }

        sendResponse(".");
    }
    catch (const SocketException&)
    {
        quitSession = true;
    }
}

// hàm RETR
void POP3Session::doRetr(string cmd_argv[], int cmd_argc){
    if (state != STATE_TRAN)
    {
        sendResponse("-ERR Vui long dang nhap truoc khi thuc hien lenh nay.");
        return;
    }

    if (cmd_argc != 2)
    {
        sendResponse("-ERR Invalid command syntax");
        return;
    }

    int mailId;
    try
    {
        mailId = stoi(cmd_argv[1]);
    }
    catch (...)
    {
        sendResponse("-ERR Invalid mail id");
        return;
    }
    POP3ServerConfig* cfg = getServerConfig();
    if (mailbox == nullptr || cfg == nullptr)
    {
        sendResponse("-ERR Loi cau hinh hoac hop thu tren server.");
        return;
    }

    set<int> deletedIds = mailbox->getDeletedMailIds(cfg->getMailBoxDir(), username);
    if (deletedIds.find(mailId) != deletedIds.end())
    {
        sendResponse("-ERR Khong tim thay mail voi ID: " + to_string(mailId));
        return;
    }

    string rawContent;
    if (!mailbox->getMailRaw(cfg->getMailBoxDir(), username, mailId, rawContent))
    {
        sendResponse("-ERR Khong tim thay mail voi ID: " + to_string(mailId));
        return;
    }

    // Dot-stuffing: them '.' o dau dong neu dong bat dau bang '.'
    string stuffed;
    size_t pos = 0;
    while (pos <= rawContent.size())
    {
        size_t next = rawContent.find('\n', pos);
        string line = (next == string::npos)
            ? rawContent.substr(pos)
            : rawContent.substr(pos, next - pos);

        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (!line.empty() && line[0] == '.')
            stuffed += ".";
        stuffed += line + "\r\n";

        if (next == string::npos)
            break;
        pos = next + 1;
    }

    try
    {
        sendResponse("+OK " + to_string(rawContent.size()) + " octets");
        slave.send(stuffed + ".\r\n");
    }
    catch (const SocketException&)
    {
        quitSession = true;
    }
}

<<<<<<< HEAD
// hàm DELE
=======
//Hàm Dele
>>>>>>> 302f46cb0943b33f94aa225b85feee0490068a46
void POP3Session::doDele(string cmd_argv[], int cmd_argc)
{
    if (state != STATE_TRAN)
    {
        sendResponse("-ERR Vui long dang nhap truoc khi thuc hien lenh nay.");
        return;
    }

    if (cmd_argc != 2)
    {
        sendResponse("-ERR Invalid command syntax");
        return;
    }

    int mailId;
    try
    {
<<<<<<< HEAD
        mailId = stoi(cmd_argv[1]);
=======
        size_t pos = 0;
        mailId = stoi(cmd_argv[1], &pos);
        if (pos != cmd_argv[1].size() || mailId <= 0)
        {
            sendResponse("-ERR Invalid mail id");
            return;
        }
>>>>>>> 302f46cb0943b33f94aa225b85feee0490068a46
    }
    catch (...)
    {
        sendResponse("-ERR Invalid mail id");
        return;
    }

    POP3ServerConfig* cfg = getServerConfig();
    if (mailbox == nullptr || cfg == nullptr)
    {
        sendResponse("-ERR Loi cau hinh hoac hop thu tren server.");
        return;
    }

<<<<<<< HEAD
    if (mailbox->markMailDeleted(cfg->getMailBoxDir(), username, mailId))
    {
        sendResponse("+OK message " + to_string(mailId) + " marked for deletion");
    }
    else
    {
        sendResponse("-ERR Khong tim thay hoac mail da bi danh dau xoa: " + to_string(mailId));
    }
}

=======
    int rc = mailbox->markMailDeleted(cfg->getMailBoxDir(), username, mailId);
    if (rc == 0)
    {
        sendResponse("+OK message " + to_string(mailId) + " deleted");
    }
    else if (rc == -1)
    {
        sendResponse("-ERR Khong tim thay mail voi ID: " + to_string(mailId));
    }
    else if (rc == -2)
    {
        sendResponse("-ERR Mail voi ID " + to_string(mailId) + " da bi xoa truoc do.");
    }
    else
    {
        sendResponse("-ERR Loi ghi trang thai xoa mail tren server.");
    }
}


>>>>>>> 302f46cb0943b33f94aa225b85feee0490068a46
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
