#include"greenchannelfilter.h"
#include<iostream>
using namespace std;

GreenChannelFilter::GreenChannelFilter()
:Filter(6,"GreenChannel","Pixel Transform")
{
    cout<<"GreenChannelFilter constructor called"<<endl;
}

GreenChannelFilter::~GreenChannelFilter()
{
    cout<<"GreenChannelFilter destructor called"<<endl;
}


void GreenChannelFilter::apply(Image& img)
{
    cout<<"Applying GreenChannel..."<<endl;
    for(int row=0;row<img.getHeight();row++)
    {
        for(int col=0;col<img.getWidth();col++)
        {
            Pixel& p=img.at(row,col);
            p.setR(0);
            p.setB(0);
        }
    }
}
