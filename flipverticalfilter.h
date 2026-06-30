#ifndef flipverticalfilter_h
#define flipverticalfilter_h

#include "filter.h"

class FlipVerticalFilter:public Filter 
{
public:
    FlipVerticalFilter();
     ~FlipVerticalFilter();
    void apply(Image& img)override;
};

#endif
