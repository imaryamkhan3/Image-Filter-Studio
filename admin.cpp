#include"admin.h"
#include<iostream>
using namespace std;

//static because fixed cant be changed 
string Admin::admin_cnic="0000000000000";
string Admin::admin_pwd="Admin12";

Admin::Admin():User("Admin","Admin12")
{
    cout<<"Admin constructor called"<<endl;
}

Admin::~Admin()
{
    cout<<"Admin destructor called"<<endl;
}

string Admin::getRole()
{
    return "Admin";
}

void Admin::login()
{
    string enteredCNIC,enteredPwd;
    int attempts=0;
     cout<<endl;
    cout<<"- Admin Login :"<<endl;

    while(attempts<3)
    {
        cout<<"Enter CNIC: ";
        cin>>enteredCNIC;
        cout<<"Enter Password: ";
        cin>>enteredPwd;

        if(enteredCNIC==admin_cnic && enteredPwd==admin_pwd)
        {
            cout<<"Login successful! Welcome Admin."<<endl;
            showMenu();
            return;
        }
        else
        {
            attempts++;
            cout<<"Invalid credentials. Attempts left: "<<3-attempts<<endl;
        }
    }
    cout<<"Too many failed attempts. Returning to main menu."<<endl;
}

void Admin::showMenu()
{
    int choice;
    do
    {     cout<<endl<<endl;
        cout<<"╔══════════════════════════════════════════╗"<<endl;
        cout<<"║    ADMIN PANEL : Image Filter Studio     ║"<<endl;
        cout<<"╠══════════════════════════════════════════╣"<<endl;
        cout<<"║  1. Manage Filter Catalog                ║"<<endl;
        cout<<"║  2. Manage Customers                     ║"<<endl;
        cout<<"║  3. View All Sessions                    ║"<<endl;
        cout<<"║  4. Logout                               ║"<<endl;
        cout<<"╚══════════════════════════════════════════╝"<<endl;
        cout<<"Your choice: ";
        cin>>choice;
        cout<<endl;
        cout<<endl;
        if(choice==1)
        {
            manageFilterCatalog(); //for filter access
        }
        else if(choice==2)
        {
            manageCustomers(); // for handling customers
        }
        else if(choice==3)
        {
            viewAllSessions(); // to view sessions 
        }
        else if(choice==4)
        {
            cout<<"Logging out..."<<endl;
        }
        else
        {
            cout<<"Invalid choice."<<endl;
        }
    }
    while(choice!=4);
}


void Admin::manageFilterCatalog()
{
    CatalogFileMgr cfm;
    int choice;
    do
    {
        int count=0;
        Filter** catalog=cfm.loadCatalog(count);
        if(catalog==nullptr)
        {
            cout<<"Catalog empty."<<endl;
            return;
        }
        cout<<"\n=== Filter Catalog ==="<<endl;
        for(int i=0;i<count;i++)
        {
            cout<<catalog[i]->getId()<<"  "
                <<catalog[i]->getName()<<"  ["
                <<catalog[i]->getCategory()<<"]  "
                <<(catalog[i]->getIsEnabled()?"Enabled":"Disabled")
                <<endl;
        }
        cout<<"Enter filter ID to change (enable/disable)(0 to go back): ";
        cin>>choice;
        if(choice!=0)
        {
            cfm.toggleFilter(choice);
        }
        for(int i=0;i<count;i++)
            delete catalog[i];
        delete[] catalog;
    }
    while(choice!=0);
}

void Admin::manageCustomers()
{
    CustomerFileMgr cfm;
    BlockedCNICMgr bcm;
    int choice;
    do
    {
        cout<<"\n╔══════════════════════════════════════════╗"<<endl;
        cout<<"║         MANAGE CUSTOMERS                 ║"<<endl;
        cout<<"╠══════════════════════════════════════════╣"<<endl;
        cout<<"║  1. View All Customers                   ║"<<endl;
        cout<<"║  2. Search by CNIC                       ║"<<endl;
        cout<<"║  3. Block Customer                       ║"<<endl;
        cout<<"║  4. Delete Customer                      ║"<<endl;
        cout<<"║  5. Back                                 ║"<<endl;
        cout<<"╚══════════════════════════════════════════╝"<<endl;
        cout<<"Your choice: ";
        cin>>choice;
        cout<<endl;
        cout<<endl;
        if(choice==1)
        {
            int count=0;
            Customer** all=cfm.loadAll(count);
            if(all==nullptr)
            {
                cout<<"No customers found."<<endl;
            }
            else
            {
                cout<<"\n=== All Customers ==="<<endl;
                cout<<"CNIC          | Name           | City     | Status"<<endl;
                cout<<"--------------------------------------------------------"<<endl;
                for(int i=0;i<count;i++)
                {
                    cout<<all[i]->getCNIC()<<"  | "
                        <<all[i]->getName()<<"  | "
                        <<all[i]->getCity()<<"  | "
                        <<(all[i]->getIsBlocked()?"BLOCKED":"Active")
                        <<endl;
                }
                for(int i=0;i<count;i++) 
                   delete all[i];
                delete[] all;
            }
        }
        else if(choice==2)
        {
            string cnic;
            cout<<"Enter CNIC to search: ";
            cin>>cnic;
            Customer* c=cfm.findByCNIC(cnic);
            if(c==nullptr)
            {
                cout<<"Customer not found."<<endl;
            }
            else
            {
                cout<<"CNIC: "<<c->getCNIC()<<endl;
                cout<<"Name: "<<c->getName()<<endl;
                cout<<"City: "<<c->getCity()<<endl;
                cout<<"Status: "<<(c->getIsBlocked()?"BLOCKED":"Active")<<endl;
                delete c;
            }
        }
        else if(choice==3)
        {
            string cnic;
            cout<<"Enter CNIC to block: ";
            cin>>cnic;
            cfm.blockCustomer(cnic);
            bcm.addCNIC(cnic);
        }
        else if(choice==4)
        {
            string cnic;
            cout<<"Enter CNIC to delete: ";
            cin>>cnic;
            cfm.deleteCustomer(cnic);
            bcm.addCNIC(cnic);
        }
    }
    while(choice!=5);
}

void Admin::viewAllSessions()
{
    SessionFileMgr sfm;
    int count=0;
    string* sessions=sfm.loadAllSessions(count);
    if(sessions==nullptr)
    {
        cout<<"No sessions found."<<endl;
        return;
    }
    cout<<"\n=== All Sessions ==="<<endl;
    for(int i=0;i<count;i++)
    {
        cout<<i+1<<". "<<sessions[i]<<endl;
    }
    cout<<"Total sessions: "<<count<<endl;
    delete[] sessions;
}
