#include"flipverticalfilter.h"
#include<iostream>
using namespace std;

FlipVerticalFilter::FlipVerticalFilter()
:Filter(10,"FlipVertical","Geometric")
{
    cout<<"FlipVerticalFilter constructor called"<<endl;
}
FlipVerticalFilter::~FlipVerticalFilter()
{
    cout<<"FlipVerticalFilter destructor called"<<endl;
}

void FlipVerticalFilter::apply(Image& img)
{
    cout<<"Applying FlipVertical..."<<endl;
    for(int row=0;row<img.getHeight()/2;row++)
    {
        for(int col=0;col<img.getWidth();col++)
        {
            Pixel temp=img.at(row,col);
            img.at(row,col)=img.at(img.getHeight()-1-row,col);
            img.at(img.getHeight()-1-row,col)=temp;
        }
    }
}
