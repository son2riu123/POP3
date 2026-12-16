#include "MailBoxManager.h"
#include <fstream>
#include <filesystem>
#include <iostream>
#include <algorithm>

namespace fs = std::filesystem;

MailboxManager::MailboxManager() {}
MailboxManager::~MailboxManager() {}

set<int> MailboxManager::getDeletedMailIds(const string& baseDir, const string& user) {
    set<int> deletedIds;
    string path = baseDir + "/" + user + "/deleted.txt";
    ifstream f(path);
    int id;
    while (f >> id) {
        deletedIds.insert(id);
    }
    return deletedIds;
}

vector<EmailMeta> MailboxManager::getActiveMails(const string& baseDir, const string& user) {
    vector<EmailMeta> activeMails;
    set<int> deleted = getDeletedMailIds(baseDir, user);
    string userDir = baseDir + "/" + user;

    cerr << "[DEBUG] userDir=" << fs::absolute(userDir)
         << " exists=" << fs::exists(userDir) << endl;
    if (!fs::exists(userDir)) return activeMails;

    for (const auto& entry : fs::directory_iterator(userDir)) {
        if (entry.is_regular_file() && entry.path().extension() == ".mail") {
            string filename = entry.path().stem().string();
            try {
                int id = stoi(filename);
                if (deleted.find(id) == deleted.end()) {
                    EmailMeta meta;
                    meta.id = id;
                    meta.size = (int)fs::file_size(entry.path());
                    
                    // Read subject
                    ifstream f(entry.path());
                    string line;
                    meta.subject = "No Subject";
                    while (getline(f, line)) {
                        if (!line.empty() && line.back() == '\r') line.pop_back();
                        if (line.empty()) break;                 // het header
                        if (line.compare(0, 9, "Subject: ") == 0) {
                            meta.subject = line.substr(9);
                            break;
                        }
                    }
                    activeMails.push_back(meta);
                }
            } catch (...) {}
        }
    }
    sort(activeMails.begin(), activeMails.end(), [](const EmailMeta& a, const EmailMeta& b) {
        return a.id < b.id;
    });
    return activeMails;
}

bool MailboxManager::getMailRaw(const string& baseDir, const string& user, int mailId, string& outRaw) {
    string path = baseDir + "/" + user + "/" + to_string(mailId) + ".mail";
    if (!fs::exists(path)) return false;
    
    ifstream f(path, ios::binary);
    outRaw.assign((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    return true;
}

void MailboxManager::purgeMarkedDeletedMails(const string& baseDir) {
    if (!fs::exists(baseDir)) return;
    for (const auto& entry : fs::directory_iterator(baseDir)) {
        if (entry.is_directory()) {
            string user = entry.path().filename().string();
            set<int> deleted = getDeletedMailIds(baseDir, user);
            for (int id : deleted) {
                fs::path mailPath = entry.path() / (to_string(id) + ".mail");
                if (fs::exists(mailPath)) fs::remove(mailPath);
            }
            fs::path deletedPath = entry.path() / "deleted.txt";
            if (fs::exists(deletedPath)) fs::remove(deletedPath);
        }
    }
}
