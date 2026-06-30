#include"fliphorizontalfilter.h"
#include<iostream>
using namespace std;

FlipHorizontalFilter::FlipHorizontalFilter()
:Filter(9,"FlipHorizontal","Geometric")
{
    cout<<"FlipHorizontalFilter constructor called"<<endl;
}
FlipHorizontalFilter::~FlipHorizontalFilter()
{
    cout<<"FlipHorizontalFilter desstructor called"<<endl;
}
void FlipHorizontalFilter::apply(Image& img)
{
    cout<<"Applying FlipHorizontal..."<<endl;
    for(int row=0;row<img.getHeight();row++)
    {
        for(int col=0;col<img.getWidth()/2;col++)
        {
            Pixel temp=img.at(row,col);
            img.at(row,col)=img.at(row,img.getWidth()-1-col);
            img.at(row,img.getWidth()-1-col)=temp;
        }
    }
}
