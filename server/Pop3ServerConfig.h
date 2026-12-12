#ifndef POP3_SERVER_CONFIG_H_
#define POP3_SERVER_CONFIG_H_

#include "serverconfig.h"
#include <string>

using namespace std;




class POP3ServerConfig : public ServerConfig {
private:
    string mailBoxDir;




public:
    POP3ServerConfig();
    ~POP3ServerConfig();
    // virtual ~POP3ServerConfig();

    void setMailBoxDir(const string& dir);
    bool loadAccountsFromFile(const string& fileName);

    
    const string& getMailBoxDir() const;

    
};

#endif // POP3_SERVER_CONFIG_H_
