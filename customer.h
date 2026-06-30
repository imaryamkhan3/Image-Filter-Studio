#ifndef customer_h
#define customer_h

#include "user.h"
#include "validator.h"
#include "customerfilemgr.h"
#include<string>
using namespace std;
class FilterSession;  
#include"catalogfilemgr.h"
#include"sessionfilemgr.h"
 
class Customer:public User 
{
private:
    string cnic;
    string gender;
    string phone;
    string city;
    bool isBlocked;
FilterSession* session; 
    int sessionCount;
    int loginAttempts;

public:
    Customer(string cnic, string name, string pwd,
             string gender, string phone, string city);

    void showMenu();
    void login();
    string getRole() override;
    string getPassword() const;
string getGender() const;
string getPhone() const;
string getCity() const;

   int getSessionCount() const;
   
    void registerCustomer();
    void loadImage();
    void buildPipeline();
    void viewHistory();

    string getCNIC() const;
    bool getIsBlocked() const;
    void setIsBlocked(bool val);
    
~Customer();
};

#endif
