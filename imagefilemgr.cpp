#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include"stb_image.h"
#include"stb_image_write.h"
#include"imagefilemgr.h"
#include<iostream>
#include <stdexcept>
using namespace std;

ImageFileMgr::ImageFileMgr()
{
  cout<<"Image mgr constructor called"<<endl;
}
ImageFileMgr::~ImageFileMgr()
{
  cout<<"Image mgr destructor called"<<endl;
}

Image* ImageFileMgr::loadImage(string path)
{
    try
    {
        int w,h,channels;
        unsigned char* data=stbi_load(path.c_str(),&w,&h,&channels,3);
        if(data==nullptr)
           throw runtime_error("Cannot load image: "+path);
        Image* img=new Image(w,h);//it then makes pixel 2d array that stores the grid
        for(int row=0;row<h;row++)
        {
            for(int col=0;col<w;col++)
            {
                int index=3*(row*w+col);
                img->at(row,col).setR(data[index]);//r
                img->at(row,col).setG(data[index+1]);//g
                img->at(row,col).setB(data[index+2]);//b
            }
        }
        stbi_image_free(data);
        cout<<"Image loaded: "<<w<<" x "<<h<<" pixels"<<endl;
        return img;
    }
    //exception is basically the class and gets pointer of the error
    catch(exception& e)
    {
        cout<<"Image error: "<<e.what()<<endl;
    }
    return nullptr;
}
/*
   simple mehtod without using try and catch: 
   
   int w,h,channels;
    unsigned char* data=stbi_load(path.c_str(),&w,&h,&channels,3);
    if(data==nullptr)
    {
        cout<<"Failed to load image: "<<path<<endl;
        return nullptr;
    }
    Image* img=new Image(w,h);
    for(int row=0;row<h;row++)
    {
        for(int col=0;col<w;col++)
        {
            int index=3*(row*w+col);
            int r=data[index];
            int g=data[index+1];
            int b=data[index+2];
            img->at(row,col).setR(r);
            img->at(row,col).setG(g);
            img->at(row,col).setB(b);
        }
    }
    stbi_image_free(data);
    cout<<"Image loaded: "<<w<<" x "<<h<<" pixels"<<endl;
    return img;
*/

void ImageFileMgr::saveAsPNG(Image* img,string path)
{
    int w=img->getWidth();
    int h=img->getHeight();
    unsigned char* data=new unsigned char[w*h*3];
    for(int row=0;row<h;row++)
    {
        for(int col=0;col<w;col++)
        {
            int index=3*(row*w+col);
            data[index]  =img->at(row,col).getR();//r
            data[index+1]=img->at(row,col).getG();//g
            data[index+2]=img->at(row,col).getB();//b
        }
    }
    stbi_write_png(path.c_str(),w,h,3,data,w*3);
    delete[] data;
    cout<<"Saving as PNG to: "<<path<<endl;
}

void ImageFileMgr::saveAsJPG(Image* img,string path)
{
    int w=img->getWidth();
    int h=img->getHeight();
    unsigned char* data=new unsigned char[w*h*3];
    for(int row=0;row<h;row++)
    {
        for(int col=0;col<w;col++)
        {
            int index=3*(row*w+col);
            data[index]  =img->at(row,col).getR();
            data[index+1]=img->at(row,col).getG();
            data[index+2]=img->at(row,col).getB();
        }
    }
    stbi_write_jpg(path.c_str(),w,h,3,data,90);
    delete[] data;
    cout<<"Saving as JPG to: "<<path<<endl;
}

bool ImageFileMgr::isJPG(string path)
{
    int len=0;
    while(path[len]!='\0') len++;
    if(len<4) return false;
    string ext="";
    ext+=path[len-4];
    ext+=path[len-3];
    ext+=path[len-2];
    ext+=path[len-1];
    return ext==".jpg"||ext==".JPG";
}

bool ImageFileMgr::isPNG(string path)
{
    int len=0;
    while(path[len]!='\0') len++;
    if(len<4) return false;
    string ext="";
    ext+=path[len-4];
    ext+=path[len-3];
    ext+=path[len-2];
    ext+=path[len-1];
    return ext==".png"||ext==".PNG";
}
