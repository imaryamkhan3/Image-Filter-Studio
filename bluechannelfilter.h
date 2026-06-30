#ifndef bluechannelfilter_h
#define bluechannelfilter_h

#include "filter.h"
class BlueChannelFilter:public Filter
{
public:
    BlueChannelFilter();
     ~BlueChannelFilter();
    void apply(Image& img)override;
};

#endif
