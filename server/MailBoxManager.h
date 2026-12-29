#ifndef MAILBOX_MANAGER_H_
#define MAILBOX_MANAGER_H_

#include <string>
#include <vector>
#include <set>
#include <mutex>

using namespace std;

struct EmailMeta {
    int id;
    int size;
    string subject;
};

class MailboxManager {
public:
    MailboxManager();
    ~MailboxManager();

    // Lay danh sach cac mail hop le (chua bi danh dau xoa)
    vector<EmailMeta> getActiveMails(const string& baseDir, const string& user);

    // Lay noi dung tho cua mot mail theo ID
    bool getMailRaw(const string& baseDir, const string& user, int mailId, string& outRaw);

    // Doc tap hop cac mail ID da bi danh dau xoa trong deleted.txt
    set<int> getDeletedMailIds(const string& baseDir, const string& user);

<<<<<<< HEAD
    // Danh dau xoa mot mail theo ID (ghi vao deleted.txt)
    bool markMailDeleted(const string& baseDir, const string& user, int mailId);
=======
    // Danh dau xoa mot mail (ghi ID vao deleted.txt):
    // 0: thanh cong, -1: khong tim thay mail, -2: da danh dau xoa truoc do, -3: loi ghi file
    int markMailDeleted(const string& baseDir, const string& user, int mailId);
>>>>>>> 302f46cb0943b33f94aa225b85feee0490068a46

    // Xoa vat ly cac mail bi danh dau xoa khi Server nhan lenh stop
    void purgeMarkedDeletedMails(const string& baseDir);

private:
    mutable mutex mailMutex; // dong bo khi doc/ghi file deleted.txt va thu muc hòm thư (thread safety theo báo cáo)
};

#endif // MAILBOX_MANAGER_H_
