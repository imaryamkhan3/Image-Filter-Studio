#include"invertfilter.h"
#include<iostream>
using namespace std;

InvertFilter::InvertFilter()
:Filter(2,"Invert","Pixel Transform")
{
    cout<<"InvertFilter constructor called"<<endl;
}

InvertFilter::~InvertFilter()
{
    cout<<"InvertFilter destructor called"<<endl;
}

void InvertFilter::apply(Image& img)
{
    cout<<"Applying Invert..."<<endl;
    for(int row=0;row<img.getHeight();row++)
    {
        for(int col=0;col<img.getWidth();col++)
        {
            Pixel& p=img.at(row,col);
            p.setR(255-p.getR());
            p.setG(255-p.getG());
            p.setB(255-p.getB());
        }
    }
}
