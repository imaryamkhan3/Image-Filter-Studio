#include"filtersession.h"
#include"imagefilemgr.h"
#include"sessionfilemgr.h"
#include<iostream>

#include <ctime>
#include <iomanip>
#include <sstream>
using namespace std;

FilterSession::FilterSession(string cnic)
{
    cout<<"FilterSession constructor called"<<endl;
    customerCNIC=cnic;
    image=nullptr;
    pipeline=new Filter*[10];//initially ten changed through resize function
    filterCount=0;
    capacity=10;
    timestamp=generateTimestamp();
}

FilterSession::~FilterSession()
{
    cout<<"FilterSession destructor called"<<endl;
    if(image!=nullptr)
    {
        delete image;
        image=nullptr;
    }
    //only deleting array not the filters
    delete[] pipeline;
}
//load image 
void FilterSession::loadImage(string path)
{
    if(image!=nullptr)
    {
        delete image;
        image=nullptr;
    }
    ImageFileMgr ifm;
    image=ifm.loadImage(path);
    if(image!=nullptr)
    {
        cout<<"Image loaded: "<<image->getWidth()
            <<" x "<<image->getHeight()<<" pixels"<<endl;
        image->displayASCII();
    }
    else
    {
        cout<<"Failed to load image."<<endl;
    }
}
void FilterSession::setImage(Image* img)
{
    if(image!=nullptr)
    {
        delete image;
    }
    image=img;
}
//because min is 10 filter wen user wants to add more it will increase the size dynamically
void FilterSession::resize()
{
    capacity=capacity*2;
    Filter** newPipeline=new Filter*[capacity];
    for(int i=0;i<filterCount;i++)
    {
        newPipeline[i]=pipeline[i];
    }
    delete[] pipeline;
    pipeline=newPipeline;
}

FilterSession& FilterSession::addFilter(Filter* f)
{
    if(filterCount==capacity)
    {
        resize();
    }
    pipeline[filterCount]=f;
    filterCount++;
    cout<<"Added: "<<f->getName()<<endl;
    cout<<"Pipeline: [ ";
    for(int i=0;i<filterCount;i++)
    {
        cout<<pipeline[i]->getName();
        if(i<filterCount-1) cout<<" -> ";
    }
    cout<<" ]"<<endl;
    return *this;
}

void FilterSession::applyPipeline()
{
    if(image==nullptr)
    {
        cout<<"No image loaded."<<endl;
        return;
    }
    if(filterCount==0)
    {
        cout<<"Pipeline is empty."<<endl;
        return;
    }
    cout<<"\n=== Applying Pipeline ==="<<endl;

    // friend access — accessing private members directly
    cout<<"Image dimensions (via friend): "
        <<image->width<<" x "<<image->height<<endl;

    for(int i=0;i<filterCount;i++)
    {
        cout<<"Applying filter "<<i+1<<"/"
            <<filterCount<<": "
            <<pipeline[i]->getName()<<"..."<<endl;
        pipeline[i]->apply(*image);//runtime polymorphism — correct apply() called based on actual filter type
        image->displayASCII();
    }
    cout<<"All "<<filterCount<<" filters applied."<<endl;
}
void FilterSession::saveResult()
{
    if(image==nullptr)
    {
        cout<<"No image to save."<<endl;
        return;
    }
    cout<<"Save result? (y/n): ";
    char choice;
    cin>>choice;
    if(choice=='y'||choice=='Y')
    {
        cout<<"Select format:"<<endl;
        cout<<"1. PNG"<<endl;
        cout<<"2. JPG"<<endl;
        cout<<"Your choice: ";
        int format;
        cin>>format;

        string outputFile;
        ImageFileMgr ifm;

        if(format==1)
        {
            outputFile=customerCNIC+"_"+timestamp+".png";
            ifm.saveAsPNG(image,outputFile);
        }
        else if(format==2)
        {
            outputFile=customerCNIC+"_"+timestamp+".jpg";
            ifm.saveAsJPG(image,outputFile);
        }
        else
        {
            cout<<"Invalid format. Saving as PNG by default."<<endl;
            outputFile=customerCNIC+"_"+timestamp+".png";
            ifm.saveAsPNG(image,outputFile);
        }

        cout<<"Image saved successfully."<<endl;
        cout<<"Open the file in any image viewer to see your result."<<endl;

        SessionFileMgr sfm;
        sfm.appendSession(customerCNIC,timestamp,
                          getPipelineString(),outputFile);
        cout<<"Session recorded in sessions.txt."<<endl;
    }
}

string FilterSession::generateTimestamp()
{
    time_t t = time(0);//current time in secs

    stringstream ss;//string stream
    ss << put_time(localtime(&t), "%Y%m%d_%H%M%S");//format time

    return ss.str();
}

string FilterSession::getPipelineString() const
{
    string result="";
    for(int i=0;i<filterCount;i++)
    {
        result+=pipeline[i]->getName();
        if(i<filterCount-1) result+=">";
    }
    return result;
}
