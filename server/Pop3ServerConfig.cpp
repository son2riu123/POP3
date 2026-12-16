#include <fstream>
#include <iostream>
#include "Pop3ServerConfig.h"



POP3ServerConfig::POP3ServerConfig()
{
    timeout = 0;      // ServerConfig khong khoi tao timeout -> gan gia tri mac dinh
    mailBoxDir = "data/storage";
}

POP3ServerConfig::~POP3ServerConfig()
{
}

void POP3ServerConfig::setMailBoxDir(const string& dir)
{
    mailBoxDir = dir;
}

const string& POP3ServerConfig::getMailBoxDir() const
{
    return mailBoxDir;
}

static void trimCR(string& line)
{
    if (!line.empty() && line.back() == '\r') // file soan tren Windows
        line.pop_back();
}

/*
 *  File tai khoan: moi dong  username=password
 */
bool POP3ServerConfig::loadAccountsFromFile(const string& fileName)
{
    ifstream f(fileName);
    if (!f.good())
    {
        cerr << "Error: cannot open account file " << fileName << endl;
        return false;
    }
    string line, user, pass;
    while (getline(f, line))
    {
        trimCR(line);
        if (readAttribute(line, user, pass) && !user.empty())
        {
            Account* acc = new Account(user);
            acc->setPassword(pass);
            addAccount(acc);
        }
    }
    return true;
}



