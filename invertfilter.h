#ifndef invertfilter_h
#define invertfilter_h

#include "filter.h"

class InvertFilter:public Filter 
{
public:
    InvertFilter();
    ~InvertFilter();
    void apply(Image& img) override;
};

#endif
