#include"image.h"
#include<iostream>
using namespace std;

Image::Image(int w,int h)
{
    cout<<"Image constructor called"<<endl;
    width=w;
    height=h;
    grid=new Pixel*[height];
    for(int i=0;i<height;i++)
    {
        grid[i]=new Pixel[width];
    }
}

Image::Image(const Image& i)
{
    cout<<"Image copy constructor called"<<endl;
    width=i.width;
    height=i.height;
    grid=new Pixel*[height];
    for(int row=0;row<height;row++)
    {
        grid[row]=new Pixel[width];
        for(int col=0;col<width;col++)
        {
            grid[row][col]=i.grid[row][col];
        }
    }
}

Image::~Image()
{
    cout<<"Image destructor called"<<endl;
    for(int i=0;i<height;i++)
    {
        delete[] grid[i];
    }
    delete[] grid;
}

Pixel& Image::at(int row,int col)
{
    return grid[row][col];
}

int Image::getWidth() const
{
    return width;
}

int Image::getHeight() const
{
    return height;
}

void Image::displayASCII() const
{
    cout<<"\n=== Image Preview ("<<width<<" x "<<height<<") ==="<<endl;
      cout<<endl;
     int scaleX=width/80;
    int scaleY=height/30;
    for(int row=0;row<height;row=row+scaleY)
    {
        for(int col=0;col<width;col+=scaleX)
        {
            cout<<grid[row][col].toAsciiChar();
        }
        cout<<"\n";
    }
    cout<<endl<<endl<<"Image size: "<<width<<" x "<<height
        <<" | Total pixels: "<<width*height<<endl;
}

void Image::generatePattern()
{
    cout<<"Generating test pattern..."<<endl;
    for(int row=0;row<height;row++)
    {
        for(int col=0;col<width;col++)
        {
           int r=Pixel::clamp((row*255)/height);
           int g=Pixel::clamp((col*255)/width);
           int b=Pixel::clamp(((row+col)*255)/(width+height));
           grid[row][col]=Pixel(r,g,b);
       }
    }
    cout<<"Test pattern generated."<<endl;
}

bool Image::loadFromFile(string path)
{
    return true;
}

void Image::save(string path)
{
}

void Image::show()
{
    displayASCII();
}
