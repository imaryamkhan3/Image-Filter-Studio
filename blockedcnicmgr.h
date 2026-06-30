#ifndef blockedcnicmgr_h
#define blockedcnicmgr_h
#include <string>
using namespace std;

class BlockedCNICMgr 
{
private:
    string filename;

public:
    BlockedCNICMgr();
~BlockedCNICMgr();
    void addCNIC(string cnic);
    bool isBlocked(string cnic);
};

#endif
