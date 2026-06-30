#include"user.h"
#include<iostream>
using namespace std;

User::User(string name,string pwd)
{
    cout<<"User constructor called"<<endl;
    fullName=name;
    password=pwd;
}

string User::getName() const
{
    return fullName;
}

User::~User()
{
    cout<<"User destructor called"<<endl;
}
