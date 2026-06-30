#ifndef brightnessfilter_h
#define brightnessfilter_h

#include "filter.h"
class BrightnessFilter : public Filter 
{
private:
    int level;

public:
    BrightnessFilter(int level);
 ~BrightnessFilter();
    void apply(Image& img) override;
    int getLevel() const;
};

#endif
