#ifndef fliphorizontalfilter_h
#define fliphorizontalfilter_h

#include "filter.h"

class FlipHorizontalFilter:public Filter 
{
public:
    FlipHorizontalFilter();
     ~FlipHorizontalFilter();
    void apply(Image& img)override;
};

#endif
