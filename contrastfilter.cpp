#include"contrastfilter.h"
#include<iostream>
using namespace std;

ContrastFilter::ContrastFilter()
:Filter(4,"Contrast","Pixel Transform")
{
    cout<<"ContrastFilter constructor called"<<endl;
}
ContrastFilter::~ContrastFilter()
{
    cout<<"ContrastFilter destructor called"<<endl;
}

void ContrastFilter::apply(Image& img)
{
    cout<<"Applying Contrast..."<<endl;


    int minVal=255;
    int maxVal=0;
    for(int row=0;row<img.getHeight();row++)
    {
        for(int col=0;col<img.getWidth();col++)
        {
            Pixel& p=img.at(row,col);
            if(p.getR()<minVal) minVal=p.getR();
            if(p.getG()<minVal) minVal=p.getG();
            if(p.getB()<minVal) minVal=p.getB();
            if(p.getR()>maxVal) maxVal=p.getR();
            if(p.getG()>maxVal) maxVal=p.getG();
            if(p.getB()>maxVal) maxVal=p.getB();
        }
    }

    // avoid division by zero
    if(maxVal==minVal) return;

    // apply contrast stretch
    for(int row=0;row<img.getHeight();row++)
    {
        for(int col=0;col<img.getWidth();col++)
        {
            Pixel& p=img.at(row,col);
            int r=(p.getR()-minVal)*255/(maxVal-minVal);
            int g=(p.getG()-minVal)*255/(maxVal-minVal);
            int b=(p.getB()-minVal)*255/(maxVal-minVal);
            p.setR(r);
            p.setG(g);
            p.setB(b);
        }
    }
}
