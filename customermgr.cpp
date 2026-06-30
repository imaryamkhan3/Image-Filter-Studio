#include "customerfilemgr.h"
#include<iostream>
#include<fstream>
#include"customer.h"
#include <stdexcept>
using namespace std;

CustomerFileMgr::CustomerFileMgr()
{
    cout<<"Customer mgr constructor called"<<endl;
    filename="customers.txt";
}
CustomerFileMgr::~CustomerFileMgr()
{
    cout<<"Customer mgr destructor called"<<endl;
}
void CustomerFileMgr::saveCustomer(Customer c)
{
    try
    {
        ofstream file;
        file.open(filename,ios::app);
        if(!file) 
           throw runtime_error("Cannot open customers.txt");
        file<<c.getCNIC()<<"|"
            <<c.getPassword()<<"|"
            <<c.getName()<<"|"
            <<c.getGender()<<"|"
            <<c.getPhone()<<"|"
            <<c.getCity()<<"|"
            <<c.getIsBlocked()<<"\n";
        file.close();
    }
    catch(exception& e)
    {
        cout<<"File error: "<<e.what()<<endl;
    }
}
Customer* CustomerFileMgr::findByCNIC(string cnic)
{
    ifstream file;
    file.open(filename);
    if(!file)
    {
        cout<<"Error opening customers.txt"<<endl;
        return nullptr;
    }
    string line;
    while(getline(file,line))
    {
        if(line=="") continue;
        string tokens[7];
        int tokenIndex=0;
        string current="";
        int i=0;
        while(line[i]!='\0')
        {
            if(line[i]=='|')
            {
                tokens[tokenIndex]=current;
                tokenIndex++;
                current="";
            }
            else
            {
                current+=line[i];
            }
            i++;
        }
        tokens[tokenIndex]=current;

        if(tokens[0]==cnic)
        {
            file.close();
            Customer* c=new Customer(
                tokens[0],
                tokens[2],
                tokens[1],
                tokens[3],
                tokens[4],
                tokens[5]
            );
            if(tokens[6]=="1")
            {
                c->setIsBlocked(true);
            }
            return c;
        }
    }
    file.close();
    return nullptr;
}
Customer** CustomerFileMgr::loadAll(int& count)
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
        if(line!="")
        {
            count++;
        }
    }
    file.close();

    if(count==0)
    {
        return nullptr;
    }

    Customer** temp=new Customer*[count];
    file.clear(); 
    file.open(filename);
    int index=0;
    while(getline(file,line))
    {
        if(line=="") continue;
        string tokens[7];
        int tokenIndex=0;
        string current="";
        int i=0;
        while(line[i]!='\0')
        {
            if(line[i]=='|')
            {
                tokens[tokenIndex]=current;
                tokenIndex++;
                current="";
            }
            else
            {
                current+=line[i];
            }
            i++;
        }
        tokens[tokenIndex]=current;

        temp[index]=new Customer(
            tokens[0],
            tokens[2],
            tokens[1],
            tokens[3],
            tokens[4],
            tokens[5]
        );
        if(tokens[6]=="1")
        {
            temp[index]->setIsBlocked(true);
        }
        index++;
    }
    file.close();
    return temp;
}
bool CustomerFileMgr::cnicExists(string cnic)
{
    Customer* c=findByCNIC(cnic);
    if(c!=nullptr)
    {
        delete c;
        return true;
    }
    return false;
}
void CustomerFileMgr::blockCustomer(string cnic)
{
    int count=0;
    Customer** all=loadAll(count);
    if(all==nullptr)
    {
        cout<<"No customers found."<<endl;
        return;
    }
    bool found=false;
    for(int i=0;i<count;i++)
    {
        if(all[i]->getCNIC()==cnic)
        {
            all[i]->setIsBlocked(true);
            found=true;
        }
    }
    if(!found)
    {
        cout<<"Customer not found."<<endl;
        for(int i=0;i<count;i++) delete all[i];
        delete[] all;
        return;
    }
    ofstream file;
    file.open(filename);
    if(!file)
    {
        cout<<"Error opening customers.txt"<<endl;
        for(int i=0;i<count;i++) delete all[i];
        delete[] all;
        return;
    }
    for(int i=0;i<count;i++)
    {
        file<<all[i]->getCNIC()<<"|"
            <<all[i]->getPassword()<<"|"
            <<all[i]->getName()<<"|"
            <<all[i]->getGender()<<"|"
            <<all[i]->getPhone()<<"|"
            <<all[i]->getCity()<<"|"
            <<all[i]->getIsBlocked()<<"\n";
    }
    file.close();
    for(int i=0;i<count;i++) delete all[i];
    delete[] all;
    cout<<"Customer "<<cnic<<" blocked successfully."<<endl;
}
void CustomerFileMgr::deleteCustomer(string cnic)
{
    int count=0;
    Customer** all=loadAll(count);
    if(all==nullptr)
    {
        cout<<"No customers found."<<endl;
        return;
    }
    ofstream file;
    file.open(filename);
    if(!file)
    {
        cout<<"Error opening customers.txt"<<endl;
        for(int i=0;i<count;i++) delete all[i];
        delete[] all;
        return;
    }
    bool found=false;
    for(int i=0;i<count;i++)
    {
        if(all[i]->getCNIC()==cnic)
        {
            found=true;
            continue;
        }
        file<<all[i]->getCNIC()<<"|"
            <<all[i]->getPassword()<<"|"
            <<all[i]->getName()<<"|"
            <<all[i]->getGender()<<"|"
            <<all[i]->getPhone()<<"|"
            <<all[i]->getCity()<<"|"
            <<all[i]->getIsBlocked()<<"\n";
    }
    file.close();
    for(int i=0;i<count;i++) delete all[i];
    delete[] all;
    if(found)
    {
        cout<<"Customer "<<cnic<<" deleted successfully."<<endl;
    }
    else
    {
        cout<<"Customer not found."<<endl;
    }
}

