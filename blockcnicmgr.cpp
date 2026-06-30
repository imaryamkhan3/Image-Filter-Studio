#include"blockedcnicmgr.h"
#include<iostream>
#include<fstream>
#include <stdexcept>
using namespace std;

BlockedCNICMgr::BlockedCNICMgr()
{
   cout<<"Blocked cnic mgr constructor called"<<endl;
    filename="blocked_cnics.txt";
}
BlockedCNICMgr::~BlockedCNICMgr()
{
   cout<<"Blocked cnic mgr destructor called"<<endl;
   
}

void BlockedCNICMgr::addCNIC(string cnic)
{
    try
    {
        ofstream file;
        file.open(filename,ios::app);
        if(!file) throw runtime_error("Cannot open blocked_cnics.txt");
        file<<cnic<<"\n";
        file.close();
    }
    catch(exception& e)
    {
        cout<<"File error: "<<e.what()<<endl;
    }
}

bool BlockedCNICMgr::isBlocked(string cnic)
{
    ifstream file;
    file.open(filename);
    if(!file)
    {
        return false;
    }
    string line;
    while(getline(file,line))
    {
        if(line==cnic)
        {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}
