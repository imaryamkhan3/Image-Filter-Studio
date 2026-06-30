#include"boxblurfilter.h"
#include<iostream>
using namespace std;

BoxBlurFilter::BoxBlurFilter():Filter(8,"BoxBlur","Spatial Filter")
{
    cout<<"BoxBlurFilter constructor called"<<endl;
}
BoxBlurFilter::~BoxBlurFilter()
{
    cout<<"BoxBlurFilter destructor called"<<endl;
}

void BoxBlurFilter::apply(Image& img)
{
    cout<<"Applying BoxBlur..."<<endl;

    // work on a COPY 
    Image copy=img;

    for(int row=0;row<img.getHeight();row++)
    {
        for(int col=0;col<img.getWidth();col++)
        {
            int totalR=0,totalG=0,totalB=0;
            int count=0;

            // loop through 3x3 neighbourhood
            for(int dr=-1;dr<=1;dr++)
            {
                for(int dc=-1;dc<=1;dc++)
                {
                    int nr=row+dr;
                    int nc=col+dc;

                    // check bounds — skip if out of range
                    if(nr>=0&&nr<img.getHeight()&&
                       nc>=0&&nc<img.getWidth())
                    {
                        totalR+=copy.at(nr,nc).getR();
                        totalG+=copy.at(nr,nc).getG();
                        totalB+=copy.at(nr,nc).getB();
                        count++;
                    }
                }
            }
            img.at(row,col).setR(totalR/count);
            img.at(row,col).setG(totalG/count);
            img.at(row,col).setB(totalB/count);
        }
    }
}
