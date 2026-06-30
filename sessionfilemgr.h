#ifndef sessionfilemgr_h
#define sessionfilemgr_h
#include <string>
using namespace std;

class SessionFileMgr 
{
private:
    string filename;

public:
    SessionFileMgr();
 ~SessionFileMgr();
    void appendSession(string cnic, string ts, string filters, string out);

    string* loadSessionsForCNIC(string cnic, int& count); 
    string* loadAllSessions(int& count);
};

#endif
