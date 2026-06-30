#ifndef greenchannelfilter_h
#define greenchannelfilter_h

#include "filter.h"
class GreenChannelFilter:public Filter
{
public:
    GreenChannelFilter();
    ~GreenChannelFilter();
    void apply(Image& img)override;
};

#endif
