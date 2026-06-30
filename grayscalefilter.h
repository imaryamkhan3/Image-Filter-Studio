#ifndef grayscalefilter_h
#define grayscalefilter_h

#include "filter.h"
class GrayscaleFilter : public Filter
{
public:
    GrayscaleFilter();
    ~GrayscaleFilter();
    void apply(Image& img) override;
};

#endif
