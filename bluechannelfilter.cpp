#include"bluechannelfilter.h"
#include<iostream>
using namespace std;

BlueChannelFilter::BlueChannelFilter()
:Filter(7,"BlueChannel","Pixel Transform")
{
    cout<<"BlueChannelFilter constructor called"<<endl;
}
BlueChannelFilter::~BlueChannelFilter()
{
    cout<<"BlueChannelFilter destructor called"<<endl;
}

void BlueChannelFilter::apply(Image& img)
{
    cout<<"Applying BlueChannel..."<<endl;
    for(int row=0;row<img.getHeight();row++)
    {
        for(int col=0;col<img.getWidth();col++)
        {
            Pixel& p=img.at(row,col);
            p.setR(0);
            p.setG(0);
        }
    }
}
