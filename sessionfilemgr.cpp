#include"sessionfilemgr.h"
#include<iostream>
#include<fstream>
#include <stdexcept>
using namespace std;

SessionFileMgr::SessionFileMgr()
{
  cout<<"Session mgr constructor called "<<endl;
    filename="sessions.txt";
}

SessionFileMgr::~SessionFileMgr()
{
  cout<<"Session mgr destructor called "<<endl;
}
//for vieiwng history
string* SessionFileMgr::loadSessionsForCNIC(string cnic,int& count)
{
    try
{
    count=0;
    ifstream file;
    file.open(filename);
    if(!file)
    {
        throw runtime_error("Cannot open file");
    }
    string line;
    while(getline(file,line))
    {
        if(line=="") continue;
        // check if line starts with this CNIC
        string lineCNIC="";
        int i=0;
        while(line[i]!='\0'&&line[i]!='|')
        {
            lineCNIC+=line[i];
            i++;
        }
        if(lineCNIC==cnic) count++;
    }
    file.close();

    if(count==0) return nullptr;

    string* sessions=new string[count];
    file.clear();
    file.open(filename);
    if(!file)
    {
        throw runtime_error("Cannot reopen file");
    }
    int index=0;
    while(getline(file,line))
    {
        if(line=="") continue;
        string lineCNIC="";
        int i=0;
        while(line[i]!='\0'&&line[i]!='|')
        {
            lineCNIC+=line[i];
            i++;
        }
        if(lineCNIC==cnic)
        {
            sessions[index]=line;
            index++;
        }
    }
    file.close();
    return sessions;
}
catch(exception& e)
{
    cout<<e.what()<<endl;
    return nullptr;
}
}

string* SessionFileMgr::loadAllSessions(int& count)
{
    count=0;
    ifstream file;
    file.open(filename);
    if(!file)
    {
        return nullptr;
    }
    string line;
    while(getline(file,line))
    {
        if(line!="") count++;
    }
    file.close();

    if(count==0) return nullptr;

    string* sessions=new string[count];
    file.clear();
    file.open(filename);
    int index=0;
    while(getline(file,line))
    {
        if(line=="") continue;
        sessions[index]=line;
        index++;
    }
    file.close();
    return sessions;
}

void SessionFileMgr::appendSession(string cnic,string ts,string filters,string out)
{
    try
    {
        ofstream file;
        file.open(filename,ios::app);
        if(!file) throw runtime_error("Cannot open sessions.txt");
        file<<cnic<<"|"<<ts<<"|"<<filters<<"|"<<out<<"\n";
        file.close();
    }
    catch(exception& e)
    {
        cout<<"File error: "<<e.what()<<endl;
    }
}
