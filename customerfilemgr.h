#ifndef customerfilemgr_h
#define customerfilemgr_h

#include "customer.h"
#include <string>
using namespace std;
class Customer; 
class CustomerFileMgr 
{
private:
    string filename;

public:
    CustomerFileMgr();
void saveCustomer(Customer c); 
    Customer* findByCNIC(string cnic);
~CustomerFileMgr();
    Customer** loadAll(int& count);

    void blockCustomer(string cnic);
    void deleteCustomer(string cnic);

    bool cnicExists(string cnic);
};

#endif
