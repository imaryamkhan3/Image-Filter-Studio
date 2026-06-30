#include"customer.h"
#include"filtersession.h"
#include<iostream>
using namespace std;

Customer::Customer(string cnic,string name,string pwd,
                   string gender,string phone,string city)
                   :User(name,pwd)
{
    cout<<"Customer constructor called"<<endl;
    this->cnic=cnic;
    this->gender=gender;
    this->phone=phone;
    this->city=city;
   session=nullptr; 
    isBlocked=false;
    sessionCount=0;
    loginAttempts=0;
}

Customer::~Customer()
{
    cout<<"Customer destructor called"<<endl;
    if(session!=nullptr)
    {
        delete session;
        session=nullptr;
    }
}
string Customer::getPassword() const
{
    return password;  // accessing User's protected member
}
string Customer::getGender() const
{
    return gender;
}
string Customer::getPhone() const
{
    return phone;
}
string Customer::getCity() const
{
    return city;
}

string Customer::getRole()
{
    return "Customer";
}

string Customer::getCNIC() const
{
    return cnic;
}

bool Customer::getIsBlocked() const
{
    return isBlocked;
}

void Customer::setIsBlocked(bool val)
{
    isBlocked=val;
}
void Customer::login()
{
    string enteredCNIC,enteredPwd;
    loginAttempts=0;

    cout<<"\n=== Customer Login ==="<<endl;
    cout<<endl;
    while(loginAttempts<3)
    {    cout<<endl;
        cout<<"Enter CNIC: ";
        cin>>enteredCNIC;
        cout<<"Enter Password: ";
        cin>>enteredPwd;
       cout<<endl;
        CustomerFileMgr cfm;
        Customer* found=cfm.findByCNIC(enteredCNIC);

        if(found==nullptr)
        {
            loginAttempts++;
            cout<<endl;
            cout<<"CNIC not found. Attempts left: "<<3-loginAttempts<<endl;
            cout<<endl;
        }
        else if(found->getIsBlocked())
        {
            cout<<endl;
            cout<<"Your account is blocked. Contact admin."<<endl;
            cout<<endl;
            delete found;
            return;
        }
        else if(found->getPassword()!=enteredPwd)
        {
             cout<<endl;
            loginAttempts++;
            cout<<"Wrong password. Attempts left: "<<3-loginAttempts<<endl;
              cout<<endl;
            delete found;
        }
        else
        {
            // login successful
              cout<<endl;
            cout<<"Login successful! Welcome "<<found->getName()<<endl;
              cout<<endl;
            // copy data into this object
            this->cnic=found->getCNIC();
            this->fullName=found->getName();
            this->password=found->getPassword();
            this->gender=found->getGender();
            this->phone=found->getPhone();
            this->city=found->getCity();
            this->isBlocked=found->getIsBlocked();
            this->sessionCount=found->getSessionCount();
            
            delete found;
            showMenu();
            return;
        }
    }
    cout<<"Too many failed attempts. Returning to main menu."<<endl;
}
int Customer::getSessionCount() const
{
    return sessionCount;
}
void Customer::showMenu()
{
    int choice;
    do
    {
        cout<<"\n╔══════════════════════════════════════════╗"<<endl;
        cout<<"║  Welcome, "<<fullName<<endl;
        cout<<"║  Sessions completed: "<<sessionCount<<endl;
        cout<<"╠══════════════════════════════════════════╣"<<endl;
        cout<<"║  1. Browse Filter Catalog                ║"<<endl;
        cout<<"║  2. Load Image                           ║"<<endl;
        cout<<"║  3. Build Filter Pipeline                ║"<<endl;
        cout<<"║  4. Apply Pipeline & Save Result         ║"<<endl;
        cout<<"║  5. View My Session History              ║"<<endl;
        cout<<"║  6. Logout                               ║"<<endl;
        cout<<"╚══════════════════════════════════════════╝"<<endl;
        cout<<"Your choice: ";
        cin>>choice;
cout<<endl;
cout<<endl;
        if(choice==1)
        { 
        CatalogFileMgr cfm;
        int count=0;
        Filter** catalog=cfm.loadCatalog(count);
       if(catalog==nullptr)
       {
          cout<<"No filters available."<<endl;
       }
       else
       {
        cout<<"\n=== Filter Catalog ==="<<endl;
        for(int i=0;i<count;i++)
        {
            cout<<catalog[i]->getId()<<"  "
                <<catalog[i]->getName()<<"  ["
                <<catalog[i]->getCategory()<<"]  "
                <<(catalog[i]->getIsEnabled()?"Enabled":"Disabled")
                <<endl;
        }
           for(int i=0;i<count;i++) delete catalog[i];
            delete[] catalog;
      }
        }
         else if(choice==2)
        {
            loadImage();
        }
        else if(choice==3)
        {
            buildPipeline();
        }
       
  else if(choice==4)
{
    if(session==nullptr)
    {
        cout<<"Please load an image first."<<endl;
    }
    else
    {
        session->applyPipeline();
        session->saveResult();
        sessionCount++;
    }
}
        
        else if(choice==5)
        {
            viewHistory();
        }
        else if(choice==6)
        {
            cout<<"Logging out..."<<endl;
        }
        else
        {
            cout<<"Invalid choice."<<endl;
        }
    }
    while(choice!=6);
}



void Customer::registerCustomer()
{
    string newCnic,newName,newPwd,newPwdConfirm;
    string newGender,newPhone,newCity;

    cout<<"\n=== New Customer Registration ==="<<endl;

    // CNIC
    while(true)
    {
        cout<<"Enter CNIC (13 digits): ";
        cin>>newCnic;
        if(!Validator::checkCNIC(newCnic))
        {
            cout<<"Invalid CNIC. Must be exactly 13 digits."<<endl;
        }
        else if(Validator::cnicIsBanned(newCnic))
        {
            cout<<"This CNIC is banned. Cannot register."<<endl;
            return;
        }
        else if(Validator::cnicExists(newCnic))
        {
            cout<<"CNIC already registered."<<endl;
        }
        else
        {
            break;
        }
    }

    // Full Name
    cout<<"Enter Full Name: ";
    cin.ignore();
    getline(cin,newName);

    // Password
    while(true)
    {
        cout<<"Enter Password (9 chars, 1 uppercase, 1 digit): ";
        cin>>newPwd;
        if(!Validator::checkPassword(newPwd))
        {
            cout<<"Invalid password. Must be 9 chars, 1 uppercase, 1 digit."<<endl;
        }
        else
        {
            break;
        }
    }

    // Confirm Password
    while(true)
    {
        cout<<"Confirm Password: ";
        cin>>newPwdConfirm;
        if(!Validator::matchPasswords(newPwd,newPwdConfirm))
        {
            cout<<"Passwords do not match. Try again."<<endl;
        }
        else
        {
            break;
        }
    }

    // Gender
    while(true)
    {
        cout<<"Enter Gender (M/F/O): ";
        cin>>newGender;
        if(!Validator::checkGender(newGender))
        {
            cout<<"Invalid gender. Enter M, F or O."<<endl;
        }
        else
        {
            break;
        }
    }

    // Phone
    cout<<"Enter Phone Number: ";
    cin>>newPhone;

    // City
    cout<<"Enter City: ";
    cin.ignore();
    getline(cin,newCity);

    // save to file
    Customer newCustomer(newCnic,newName,newPwd,newGender,newPhone,newCity);
    CustomerFileMgr cfm;
    cfm.saveCustomer(newCustomer);

    cout<<"Registration successful! You can now login."<<endl;
}
void Customer::loadImage()
{
    cout<<"\n=== Load Image ==="<<endl;
    cout<<"1. Load from JPG/PNG file"<<endl;
    cout<<"2. Generate test pattern"<<endl;
    cout<<"Your choice: ";
    int choice;
    cin>>choice;
    cout<<endl;
    cout<<endl;

    if(session!=nullptr)
    {
        delete session;
    }
    session=new FilterSession(cnic);

    if(choice==1)
    {
        string path;
          cout<<endl;
        cout<<"Enter path to image file: ";
        cin>>path;
          cout<<endl;
        session->loadImage(path);
    }
    else if(choice==2)
    {
        // generate test pattern
        Image* img=new Image(440,320);
        img->generatePattern();
        img->displayASCII();
        session->setImage(img);
    }
}

void Customer::buildPipeline()
{
    if(session==nullptr)
    {
        cout<<"Please load an image first."<<endl;
        return;
    }
    CatalogFileMgr cfm;
    int count=0;
    Filter** catalog=cfm.loadCatalog(count);
    if(catalog==nullptr)
    {
        cout<<"No filters available."<<endl;
        return;
    }
    cout<<"\n=== Build Filter Pipeline ==="<<endl;
    cout<<"Current pipeline: (empty)"<<endl;
    cout<<"\nAvailable Filters:"<<endl;
    cout<<endl;
    for(int i=0;i<count;i++)
    {
        if(catalog[i]->getIsEnabled())
        {
            cout<<catalog[i]->getId()<<"  " <<catalog[i]->getName()<<"  ["
                <<catalog[i]->getCategory()<<"]  Enabled"
                <<endl;
                cout<<endl;
        }
    }
    int choice;
    do
    {
        cout<<endl<<endl<<"Enter filter ID to add (0 to finish): ";
        cin>>choice;
        cout<<endl;
        if(choice==0) break;
        bool found=false;
        for(int i=0;i<count;i++)
        {
            if(catalog[i]->getId()==choice&&
               catalog[i]->getIsEnabled())
            {
                session->addFilter(catalog[i]);
                found=true;
                break;
            }
        }
        if(!found)
        {
            cout<<"Invalid or disabled filter."<<endl;
        }
    }
    while(choice!=0);
    cout<<"Pipeline finalised."<<endl<<endl;;
}

void Customer::viewHistory()
{
    SessionFileMgr sfm;
    int count=0;
    string* sessions=sfm.loadSessionsForCNIC(cnic,count);
    if(sessions==nullptr)
    {
        cout<<"No sessions found."<<endl;
        return;
    }
    cout<<"\n=== Your Session History ==="<<endl;
    for(int i=0;i<count;i++)
    {
        cout<<i+1<<". "<<sessions[i]<<endl;
    }
    cout<<"Total sessions: "<<count<<endl;
    delete[] sessions;
}
