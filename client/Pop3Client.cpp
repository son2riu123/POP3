#include "Pop3Client.h"
#include <iostream>
#include <sstream>

POP3Client::POP3Client()
{
}

POP3Client::~POP3Client()
{
    if (isConnected())
    {
        quitSession();
    }
}

bool POP3Client::openSession(const string& serverHost, unsigned short port)
{
    if (isConnected())
    {
        close();
    }

    if (!open(serverHost, port))
    {
        lastResponse = "Khong the ket noi TCP toi server";
        return false;
    }

    char respBuf[512];
    int bytes = recvGetLine(respBuf, sizeof(respBuf));
    if (bytes <= 0)
    {
        lastResponse = "Mat ket noi voi server";
        close();
        return false;
    }

    lastResponse = respBuf;
    if (lastResponse.rfind(POP3_OK, 0) != 0)
    {
        close();
        return false;
    }

    return true;
}

bool POP3Client::login(const string& username, const string& password)
{
    if (!isConnected())
    {
        lastResponse = "Chua ket noi toi server";
        return false;
    }

    char respBuf[512];

    // 1. Gui lenh USER
    string userCmd = CMD_USER + " " + username + POP3_CRLF;
    if (sendStringRequest(userCmd) <= 0)
    {
        lastResponse = "Loi gui lenh USER";
        return false;
    }

    int bytes = recvGetLine(respBuf, sizeof(respBuf));
    if (bytes <= 0)
    {
        lastResponse = "Mat ket noi khi cho phan hoi USER";
        close();
        return false;
    }
    lastResponse = respBuf;
    if (lastResponse.rfind(POP3_OK, 0) != 0)
    {
        return false;
    }

    // 2. Gui lenh PASS
    string passCmd = CMD_PASS + " " + password + POP3_CRLF;
    if (sendStringRequest(passCmd) <= 0)
    {
        lastResponse = "Loi gui lenh PASS";
        return false;
    }

    bytes = recvGetLine(respBuf, sizeof(respBuf));
    if (bytes <= 0)
    {
        lastResponse = "Mat ket noi khi cho phan hoi PASS";
        close();
        return false;
    }
    lastResponse = respBuf;
    if (lastResponse.rfind(POP3_OK, 0) != 0)
    {
        return false;
    }

    return true;
}

bool POP3Client::fetchMailList(vector<EmailMeta>& outList)
{
    outList.clear();
    if (!isConnected())
    {
        lastResponse = "Chua ket noi toi server";
        return false;
    }

    if (sendStringRequest(CMD_LIST + POP3_CRLF) <= 0)
    {
        lastResponse = "Loi gui lenh LIST";
        return false;
    }

    char respBuf[1024];
    int bytes = recvGetLine(respBuf, sizeof(respBuf));
    if (bytes <= 0)
    {
        lastResponse = "Mat ket noi khi cho phan hoi LIST";
        close();
        return false;
    }
    lastResponse = respBuf;
    if (lastResponse.rfind(POP3_OK, 0) != 0)
    {
        return false;
    }

    // Doc cac dong danh sach (<id>\t<subject>) cho den khi gap "."
    while (true)
    {
        bytes = recvGetLine(respBuf, sizeof(respBuf));
        if (bytes <= 0)
            break;

        string line = respBuf;
        if (line == POP3_TERMINATOR)
            break;

        size_t tabPos = line.find('\t');
        EmailMeta meta;
        meta.size = 0;
        if (tabPos != string::npos)
        {
            try
            {
                meta.id = stoi(line.substr(0, tabPos));
                meta.subject = line.substr(tabPos + 1);
                outList.push_back(meta);
            }
            catch (...) {}
        }
        else
        {
            istringstream iss(line);
            if (iss >> meta.id)
            {
                getline(iss, meta.subject);
                if (!meta.subject.empty() && meta.subject[0] == ' ')
                    meta.subject.erase(0, 1);
                outList.push_back(meta);
            }
        }
    }
    return true;
}

bool POP3Client::fetchMailContent(int mailId, string& rawContent)
{
    rawContent.clear();
    if (!isConnected())
    {
        lastResponse = "Chua ket noi toi server";
        return false;
    }

    string retrCmd = CMD_RETR + " " + to_string(mailId) + POP3_CRLF;
    if (sendStringRequest(retrCmd) <= 0)
    {
        lastResponse = "Loi gui lenh RETR";
        return false;
    }

    char respBuf[2048];
    int bytes = recvGetLine(respBuf, sizeof(respBuf));
    if (bytes <= 0)
    {
        lastResponse = "Mat ket noi khi cho phan hoi RETR";
        close();
        return false;
    }
    lastResponse = respBuf;
    if (lastResponse.rfind(POP3_OK, 0) != 0)
    {
        return false;
    }

    // Doc noi dung thu den khi gap dong "." (co go dot-stuffing)
    bool firstLine = true;
    while (true)
    {
        bytes = recvGetLine(respBuf, sizeof(respBuf));
        if (bytes <= 0)
            break;

        string line = respBuf;
        if (line == POP3_TERMINATOR)
            break;

        if (line.size() >= 2 && line[0] == '.' && line[1] == '.')
        {
            line.erase(0, 1);
        }

        if (!firstLine)
            rawContent += "\n";
        rawContent += line;
        firstLine = false;
    }
    return true;
}

bool POP3Client::quitSession()
{
    if (!isConnected())
        return true;

    sendStringRequest(CMD_QUIT + POP3_CRLF);
    char respBuf[256];
    int bytes = recvGetLine(respBuf, sizeof(respBuf));
    if (bytes > 0)
        lastResponse = respBuf;
    close();
    return true;
}
