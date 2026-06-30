#include"redchannelfilter.h"
#include<iostream>
using namespace std;

RedChannelFilter::RedChannelFilter()
:Filter(5,"RedChannel","Pixel Transform")
{
    cout<<"RedChannelFilter constructor called"<<endl;
}
RedChannelFilter::~RedChannelFilter()
{
    cout<<"RedChannelFilter destructor called"<<endl;
}


void RedChannelFilter::apply(Image& img)
{
    cout<<"Applying RedChannel..."<<endl;
    for(int row=0;row<img.getHeight();row++)
    {
        for(int col=0;col<img.getWidth();col++)
        {
            Pixel& p=img.at(row,col);
            p.setG(0);
            p.setB(0);
        }
    }
}
