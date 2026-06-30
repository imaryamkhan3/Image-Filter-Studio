#include"brightnessfilter.h"
#include<iostream>
using namespace std;

BrightnessFilter::BrightnessFilter(int level)
:Filter(3,"Brightness","Pixel Transform")
{
    cout<<"BrightnessFilter constructor called"<<endl;
    this->level=level;
}
BrightnessFilter::~BrightnessFilter()
{
    cout<<"BrightnessFilter destructor called"<<endl;
    
}
int BrightnessFilter::getLevel() const
{
    return level;
}

void BrightnessFilter::apply(Image& img)
{
    cout<<"Applying Brightness("<<level<<")..."<<endl;
    for(int row=0;row<img.getHeight();row++)
    {
        for(int col=0;col<img.getWidth();col++)
        {
            Pixel& p=img.at(row,col);
            p.setR(p.getR()+level);
            p.setG(p.getG()+level);
            p.setB(p.getB()+level);
        }
    }
}
