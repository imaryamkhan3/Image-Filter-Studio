#include"grayscalefilter.h"
#include<iostream>
using namespace std;

GrayscaleFilter::GrayscaleFilter()
:Filter(1,"Grayscale","Pixel Transform")
{
    cout<<"GrayscaleFilter constructor called"<<endl;
}
GrayscaleFilter::~GrayscaleFilter()
{
    cout<<endl<<endl<<"GrayscaleFilter desstructor called"<<endl;
}

void GrayscaleFilter::apply(Image& img)
{
    cout<<"Applying Grayscale..."<<endl;
    for(int row=0;row<img.getHeight();row++)
    {
        for(int col=0;col<img.getWidth();col++)
        {
            Pixel& p=img.at(row,col);
            int avg=(p.getR()+p.getG()+p.getB())/3;
            p.setR(avg);
            p.setG(avg);
            p.setB(avg);
        }
    }
}
