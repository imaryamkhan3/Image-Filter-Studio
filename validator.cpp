#include "validator.h"
#include "customerfilemgr.h"
#include "blockedcnicmgr.h"
#include<iostream>
using namespace std;

Validator::Validator()
{
  cout<<"Validator constructor called"<<endl;
}
 Validator::~Validator()
 {
   cout<<"Validator destructor called"<<endl;
 }
  
   
bool isDigit(char c)
{
    return c>='0'&&c<='9';
}

bool isUpper(char c)
{
    return c>='A'&&c<='Z';
}
bool Validator::checkCNIC(string s)
{
    int count=0;
    int i=0;
    while(s[i]!='\0')
    {
        count++;
        i++;
    }
    if(count!=13)
    {
        return false;
    }
    for(int j=0;j<count;j++)
    {
        if(!isDigit(s[j]))
        {
            return false;
        }
    }
    return true;
}

bool Validator::checkPassword(string s)
{
    int count=0;
    int i=0;
    while(s[i]!='\0')
    {
        count++;
        i++;
    }
    if(count!=9)
    {
        return false;
    }
    bool hasUpper=false;
    bool hasDigit=false;
    for(int j=0;j<count;j++)
    {
        if(isUpper(s[j]))
        {
            hasUpper=true;
        }
        if(isDigit(s[j]))
        {
            hasDigit=true;
        }
    }
    return hasUpper&&hasDigit;
}

bool Validator::checkGender(string c)
{
    if(c=="M"||
       c=="F"||c=="O")
    {
        return true;
    }
    return false;
}

bool Validator::matchPasswords(string a,string b)
{
    return a==b;
}

bool Validator::cnicExists(string cnic)
{
    CustomerFileMgr cfm;
    return cfm.cnicExists(cnic);
}

bool Validator::cnicIsBanned(string cnic)
{
    BlockedCNICMgr bfm;
    return bfm.isBlocked(cnic);
}
