#ifndef user_h
#define user_h

#include <string>
using namespace std;

class User 
{
protected:
    string fullName;
    string password;

public:
    User(string name,string pwd);

    virtual void showMenu() = 0;
    virtual void login() = 0;
    virtual string getRole() = 0;

    string getName() const;

    virtual ~User();
};

#endif
