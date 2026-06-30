#ifndef contrastfilter_h
#define contrastfilter_h

#include "filter.h"

class ContrastFilter:public Filter 
{
public:
    ContrastFilter();
    ~ContrastFilter();
    void apply(Image& img)override;
};

#endif
