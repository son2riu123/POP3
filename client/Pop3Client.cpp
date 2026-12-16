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

// VI DU MAU: doc 1 dong phan hoi va lay ma trang thai
int POP3Client::readResponse(string &line)
{
    char buffer[512];
    int bytes = recvGetLine(buffer, sizeof(buffer));
    if (bytes <= 0)
    {
        line.clear();
        lastResponse = "(mat ket noi voi server)";
        return -1;
    }
    line = buffer;
    lastResponse = line;
    print("S: " + line); // in ra de quan sat giao thuc
    
    return line.rfind("+OK", 0) == 0;
}

int POP3Client::sendCommand(const string &cmd, string &line)
{
    print("C: " + cmd);
    if (sendStringRequest(cmd + "\r\n") <= 0)
    {
        lastResponse = "(khong gui duoc lenh)";
        return -1;
    }
    return readResponse(line);
}

// bool POP3Client::openSession(const string& serverHost, unsigned short port)
// {
//     if (isConnected())
//     {
//         close();
//     }

//     if (!open(serverHost, port))
//     {
//         lastResponse = "Khong the ket noi TCP toi server";
//         return false;
//     }

//     char respBuf[512];
//     int bytes = recvGetLine(respBuf, sizeof(respBuf));
//     if (bytes <= 0)
//     {
//         lastResponse = "Mat ket noi voi server";
//         close();
//         return false;
//     }

//     lastResponse = respBuf;
//     if (lastResponse.rfind(POP3_OK, 0) != 0)
//     {
//         close();
//         return false;
//     }

//     return true;
// }
bool POP3Client::openSession(const string& serverHost, unsigned short port)
{                                           // Phiên bản của thầy viết riêng hai hàm readResponse và sendCommand để phân tách hàm cho clean 
    if (!open(serverHost, port))
        return false;
    string line;
    if (readResponse(line))
        return true;
    close();
    return false;
}

// bool POP3Client::login(const string& username, const string& password)
// {
//     if (!isConnected())
//     {
//         lastResponse = "Chua ket noi toi server";
//         return false;
//     }

//     char respBuf[512];

//     // 1. Gui lenh USER
//     string userCmd = CMD_USER + " " + username + POP3_CRLF;
//     if (sendStringRequest(userCmd) <= 0)
//     {
//         lastResponse = "Loi gui lenh USER";
//         return false;
//     }

//     int bytes = recvGetLine(respBuf, sizeof(respBuf));
//     if (bytes <= 0)
//     {
//         lastResponse = "Mat ket noi khi cho phan hoi USER";
//         close();
//         return false;
//     }
//     lastResponse = respBuf;
//     if (lastResponse.rfind(POP3_OK, 0) != 0)
//     {
//         return false;
//     }

//     // 2. Gui lenh PASS
//     string passCmd = CMD_PASS + " " + password + POP3_CRLF;
//     if (sendStringRequest(passCmd) <= 0)
//     {
//         lastResponse = "Loi gui lenh PASS";
//         return false;
//     }

//     bytes = recvGetLine(respBuf, sizeof(respBuf));
//     if (bytes <= 0)
//     {
//         lastResponse = "Mat ket noi khi cho phan hoi PASS";
//         close();
//         return false;
//     }
//     lastResponse = respBuf;
//     if (lastResponse.rfind(POP3_OK, 0) != 0)
//     {
//         return false;
//     }

//     return true;
// }
bool POP3Client::login(const string& username, const string& password)
{
    string line;
    if (!sendCommand("USER " + username, line))   // thếm ! trước hàm sendCommnad để trả vể false
    {
        return false;
    } else{
        return sendCommand("PASS " + password, line);
    } 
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
    if (!lastResponse.empty() && lastResponse.back() == '\r')
        lastResponse.pop_back();

    if (lastResponse.rfind(POP3_OK, 0) != 0)
    {
        return false;
    }

    while (true)
    {
        bytes = recvGetLine(respBuf, sizeof(respBuf));
        if (bytes < 0)
        {
            lastResponse = "Loi nhan danh sach thu";
            close();
            return false;
        }
        if (bytes == 0)
        {
            lastResponse = "Server dong ket noi som khi dang gui danh sach thu";
            close();
            return false;
        }

        string line(respBuf);
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line == POP3_TERMINATOR)
            break;

        if (line.size() >= 2 && line[0] == '.' && line[1] == '.')
        {
            line.erase(0, 1);
        }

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
            catch (...)
            {
            }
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
    if (!isConnected())
    {
        lastResponse = "Chua ket noi toi server";
        return false;
    }
    if (mailId <= 0)
    {
        lastResponse = "Mail ID khong hop le";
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
        if (bytes <= 0){
            lastResponse = "Mat ket noi khi cho phan hoi noi dung mail";
            close();
            return false;
        }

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
