#ifndef boxblurfilter_h
#define boxblurfilter_h

#include "filter.h"
class BoxBlurFilter:public Filter 
{
public:
    BoxBlurFilter();
    ~BoxBlurFilter();
    void apply(Image& img) override;
};

#endif
