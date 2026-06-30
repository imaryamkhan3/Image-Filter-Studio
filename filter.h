#ifndef filter_h
#define filter_h

#include <string>
#include "image.h"
using namespace std;

class Filter 
{
protected:
    int id;
    string name;
    string category;
    bool isEnabled;

public:
    Filter(int id,string name,string category);
 // pure virtual function — forces all subclasses to implement their own apply()
    virtual void apply(Image& img)=0;

    string getName() const;
    int getId() const;
    string getCategory() const;
    bool getIsEnabled() const;

    void setEnabled(bool val);

    virtual ~Filter();
};

#endif
