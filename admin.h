#ifndef admin_h
#define admin_h

#include "user.h"
#include "catalogfilemgr.h"
#include "customerfilemgr.h"
#include "sessionfilemgr.h"
#include "blockedcnicmgr.h"
using namespace std;
class Admin:public User
{
private:
    static string admin_cnic;
    static string admin_pwd;
public:
    Admin();
    ~Admin();
    void showMenu() override;
    void login() override;
    string getRole() override;
    void manageFilterCatalog();
    void manageCustomers();
    void viewAllSessions();
};
#endif
