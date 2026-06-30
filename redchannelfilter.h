#ifndef redchannelfilter_h
#define redchannelfilter_h
#include "filter.h"

class RedChannelFilter:public Filter 
{
public:
    RedChannelFilter();
     ~RedChannelFilter();
    void apply(Image& img) override;
};

#endif
