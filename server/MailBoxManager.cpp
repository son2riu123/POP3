#include <filesystem>
#include <fstream>
#include <iostream>
#include <algorithm>
#include "MailBoxManager.h"

namespace fs = std::filesystem;

MailboxManager::MailboxManager() {}
MailboxManager::~MailboxManager() {}

static set<int> readDeletedIdsUnsafe(const string &baseDir, const string &user)
{
    set<int> deletedIds;
    string path = baseDir + "/" + user + "/deleted.txt";
    ifstream f(path);
    int id;
    while (f >> id)
    {
        deletedIds.insert(id);
    }
    return deletedIds;
}

set<int> MailboxManager::getDeletedMailIds(const string &baseDir, const string &user)
{
    lock_guard<mutex> lock(mailMutex);
    return readDeletedIdsUnsafe(baseDir, user);
}

<<<<<<< HEAD
bool MailboxManager::markMailDeleted(const string& baseDir, const string& user, int mailId) {
    lock_guard<mutex> lock(mailMutex);
    string mailPath = baseDir + "/" + user + "/" + to_string(mailId) + ".mail";
    if (!fs::exists(mailPath)) return false;

    set<int> deleted = readDeletedIdsUnsafe(baseDir, user);
    if (deleted.find(mailId) != deleted.end()) return false;

    string deletedPath = baseDir + "/" + user + "/deleted.txt";
    ofstream f(deletedPath, ios::app);
    if (!f.is_open()) return false;
    f << mailId << "\n";
    return true;
}

vector<EmailMeta> MailboxManager::getActiveMails(const string& baseDir, const string& user) {
=======
int MailboxManager::markMailDeleted(const string &baseDir, const string &user, int mailId)
{
    lock_guard<mutex> lock(mailMutex);
    string userDir = baseDir + "/" + user;
    string mailPath = userDir + "/" + to_string(mailId) + ".mail";
    if (!fs::exists(mailPath) || !fs::is_regular_file(mailPath))
    {
        return -1;
    }

    set<int> deleted = readDeletedIdsUnsafe(baseDir, user);
    if (deleted.count(mailId))
    {
        return -2;
    }

    string deletedPath = userDir + "/deleted.txt";
    ofstream f(deletedPath, ios::app);
    if (!f.is_open())
    {
        return -3;
    }
    f << mailId << "\n";
    if (!f.good())
    {
        return -3;
    }
    return 0;
}

vector<EmailMeta> MailboxManager::getActiveMails(const string &baseDir, const string &user)
{
>>>>>>> 302f46cb0943b33f94aa225b85feee0490068a46
    lock_guard<mutex> lock(mailMutex);
    vector<EmailMeta> activeMails;
    set<int> deleted = readDeletedIdsUnsafe(baseDir, user);
    string userDir = baseDir + "/" + user;

    if (!fs::exists(userDir))
        return activeMails;

    for (const auto &entry : fs::directory_iterator(userDir))
    {
        if (entry.is_regular_file() && entry.path().extension() == ".mail")
        {
            string filename = entry.path().stem().string();
            try
            {
                int id = stoi(filename);
                if (deleted.find(id) == deleted.end())
                {
                    EmailMeta meta;
                    meta.id = id;
                    meta.size = (int)fs::file_size(entry.path());

                    ifstream f(entry.path());
                    string line;
                    meta.subject = "No Subject";
                    while (getline(f, line))
                    {
                        if (!line.empty() && line.back() == '\r')
                            line.pop_back();
                        if (line.empty())
                            break; // het header
                        if (line.compare(0, 9, "Subject: ") == 0)
                        {
                            meta.subject = line.substr(9);
                            break;
                        }
                    }
                    activeMails.push_back(meta);
                }
            }
            catch (...)
            {
            }
        }
    }
    sort(activeMails.begin(), activeMails.end(), [](const EmailMeta &a, const EmailMeta &b)
         { return a.id < b.id; });
    return activeMails;
}

bool MailboxManager::getMailRaw(const string &baseDir, const string &user, int mailId, string &outRaw)
{
    lock_guard<mutex> lock(mailMutex);
    string path = baseDir + "/" + user + "/" + to_string(mailId) + ".mail";
    if (!fs::exists(path))
        return false;

    ifstream f(path, ios::binary);
    outRaw.assign((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    return true;
}

void MailboxManager::purgeMarkedDeletedMails(const string &baseDir)
{
    lock_guard<mutex> lock(mailMutex);
    if (!fs::exists(baseDir))
        return;
    for (const auto &entry : fs::directory_iterator(baseDir))
    {
        if (entry.is_directory())
        {
            string user = entry.path().filename().string();
            set<int> deleted = readDeletedIdsUnsafe(baseDir, user);
            for (int id : deleted)
            {
                fs::path mailPath = entry.path() / (to_string(id) + ".mail");
                if (fs::exists(mailPath))
                    fs::remove(mailPath);
            }
            fs::path deletedPath = entry.path() / "deleted.txt";
            if (fs::exists(deletedPath))
                fs::remove(deletedPath);
        }
    }
}
