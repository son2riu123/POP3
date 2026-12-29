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

int POP3Client::readResponse(string& line)
{
    char buffer[512];
    int bytes = recvGetLine(buffer, sizeof(buffer));
    if (bytes <= 0)
    {
        line.clear();
        lastResponse = "(mat ket noi voi server)";
        close();
        return -1;
    }
    line = buffer;
    if (!line.empty() && line.back() == '\r')
        line.pop_back();

    lastResponse = line;
    print("S: " + line);
    return (line.rfind(POP3_OK, 0) == 0) ? 1 : 0;
}

int POP3Client::sendCommand(const string& cmd, string& line)
{
    if (!isConnected())
    {
        lastResponse = "Chua ket noi toi server";
        return -1;
    }
    print("C: " + cmd);
    if (sendStringRequest(cmd + POP3_CRLF) <= 0)
    {
        lastResponse = "(khong gui duoc lenh)";
        close();
        return -1;
    }
    return readResponse(line);
}

bool POP3Client::openSession(const string& serverHost, unsigned short port)
{
    if (isConnected())
        close();

    if (!open(serverHost, port))
    {
        lastResponse = "Khong the ket noi TCP toi server";
        return false;
    }

    string line;
    if (readResponse(line) == 1)
        return true;

    close();
    return false;
}

bool POP3Client::login(const string& username, const string& password)
{
    string line;
    if (sendCommand(CMD_USER + " " + username, line) != 1)
        return false;
    return sendCommand(CMD_PASS + " " + password, line) == 1;
}

bool POP3Client::fetchMailList(vector<EmailMeta>& outList)
{
    outList.clear();

    string headerLine;
    if (sendCommand(CMD_LIST, headerLine) != 1)
        return false;

    char respBuf[1024];
    while (true)
    {
        int bytes = recvGetLine(respBuf, sizeof(respBuf));
        if (bytes <= 0)
        {
            lastResponse = "Mat ket noi khi nhan danh sach thu";
            close();
            return false;
        }

        string line(respBuf);
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line == POP3_TERMINATOR)
            break;

        if (line.size() >= 2 && line[0] == '.' && line[1] == '.')
            line.erase(0, 1);

        EmailMeta meta;
        meta.id = 0;
        meta.size = 0;
        meta.subject.clear();

        size_t firstTab = line.find('\t');
        if (firstTab != string::npos)
        {
            try
            {
                meta.id = stoi(line.substr(0, firstTab));
                string rest = line.substr(firstTab + 1);
                size_t secondTab = rest.find('\t');
                if (secondTab != string::npos)
                {
                    meta.size = stoi(rest.substr(0, secondTab));
                    meta.subject = rest.substr(secondTab + 1);
                }
                else
                {
                    meta.subject = rest;
                }

                if (meta.id > 0)
                    outList.push_back(meta);
            }
            catch (...) {}
        }
        else
        {
            istringstream iss(line);
            if (iss >> meta.id && meta.id > 0)
            {
                getline(iss, meta.subject);
                size_t firstNonSpace = meta.subject.find_first_not_of(" \t");
                if (firstNonSpace != string::npos)
                    meta.subject.erase(0, firstNonSpace);
                else
                    meta.subject.clear();

                outList.push_back(meta);
            }
        }
    }

    return true;
}

bool POP3Client::fetchMailContent(int mailId, string& rawContent)
{
    rawContent.clear();
    if (mailId <= 0)
    {
        lastResponse = "Mail ID khong hop le";
        return false;
    }

    string headerLine;
    if (sendCommand(CMD_RETR + " " + to_string(mailId), headerLine) != 1)
        return false;

    // Doc noi dung thu den khi gap dong "." (co go dot-stuffing)
    char respBuf[2048];
    bool firstLine = true;
    while (true)
    {
        int bytes = recvGetLine(respBuf, sizeof(respBuf));
        if (bytes <= 0)
        {
            lastResponse = "Mat ket noi khi nhan noi dung mail";
            close();
            return false;
        }

        string line(respBuf);
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line == POP3_TERMINATOR)
            break;

        if (line.size() >= 2 && line[0] == '.' && line[1] == '.')
            line.erase(0, 1);

        if (!firstLine)
            rawContent += "\n";
        rawContent += line;
        firstLine = false;
    }
    return true;
}

bool POP3Client::deleteMail(int mailId)
{
    if (mailId <= 0)
    {
        lastResponse = "Mail ID khong hop le";
        return false;
    }

    string line;
    return sendCommand(CMD_DELE + " " + to_string(mailId), line) == 1;
}

bool POP3Client::quitSession()
{
    if (!isConnected())
        return true;

    string line;
    bool ok = (sendCommand(CMD_QUIT, line) == 1);
    close();
    return ok;
}
