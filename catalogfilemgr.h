#ifndef catalogfilemgr_h
#define catalogfilemgr_h

#include <string>
using namespace std;
#include "filter.h"
class CatalogFileMgr
{
private:
    string filename;

public:
    CatalogFileMgr();
   ~CatalogFileMgr();
    Filter** loadCatalog(int& count); 
    void saveCatalog(Filter** filters, int count);

    void toggleFilter(int id);
};

#endif
