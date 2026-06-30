#include"catalogfilemgr.h"
#include"grayscalefilter.h"
#include"invertfilter.h"
#include"brightnessfilter.h"
#include"contrastfilter.h"
#include"redchannelfilter.h"
#include"greenchannelfilter.h"
#include"bluechannelfilter.h"
#include"boxblurfilter.h"
#include"fliphorizontalfilter.h"
#include"flipverticalfilter.h"
#include<iostream>
#include<fstream>
#include <stdexcept>
using namespace std;

CatalogFileMgr::CatalogFileMgr()
{
   cout<<" Catalog mgr constructor called "<<endl;
    filename="catalog.txt";
}
CatalogFileMgr::~CatalogFileMgr()
{
   cout<<" Catalog mgr destructor called "<<endl;
}
Filter** CatalogFileMgr::loadCatalog(int& count)
{
     count=0;
    try
    {
      //starts reading the file
        ifstream file;
        file.open(filename);
        if(!file) throw runtime_error("Cannot open catalog.txt");
        string line;
        while(getline(file,line))
        {
            if(line!="") count++;
        }
        file.close();
        if(count==0)
            return nullptr;
        //array of pointer for storing filters 
        Filter** catalog=new Filter*[count];
        file.clear();
        file.open(filename);
        int index=0;
        while(getline(file,line))
        {
            if(line=="") continue;
            string tokens[4];//each line has 4 parameters
            int tokenIndex=0;
            string current="";
            int i=0;
            while(line[i]!='\0')
            {
                if(line[i]=='|')
                {
                    tokens[tokenIndex]=current;
                    tokenIndex++;
                    current="";
                }
                else
                {
                    current+=line[i];
                }
                i++;
            }
            tokens[tokenIndex]=current;
            int id=0;
            int j=0;
            while(tokens[0][j]!='\0')
            {
                id=id*10+(tokens[0][j]-'0');
                j++;
            }
            Filter* f=nullptr;
            if(id==1)       f=new GrayscaleFilter();
            else if(id==2)  f=new InvertFilter();
            else if(id==3)  f=new BrightnessFilter(30);
            else if(id==4)  f=new ContrastFilter();
            else if(id==5)  f=new RedChannelFilter();
            else if(id==6)  f=new GreenChannelFilter();
            else if(id==7)  f=new BlueChannelFilter();
            else if(id==8)  f=new BoxBlurFilter();
            else if(id==9)  f=new FlipHorizontalFilter();
            else if(id==10) f=new FlipVerticalFilter();
            if(f!=nullptr)
            {
                f->setEnabled(tokens[3]=="1");
                catalog[index]=f;
                index++;
            }
        }
        file.close();
        return catalog;
    }
    catch(exception& e)
    {
        cout<<"File error: "<<e.what()<<endl;
    }
    return nullptr;
}
void CatalogFileMgr::saveCatalog(Filter** filters,int count)
{
    ofstream file;
    file.open(filename);
    if(!file)
    {
        cout<<"Error opening catalog.txt"<<endl;
        return;
    }
    for(int i=0;i<count;i++)
    {
        file<<filters[i]->getId()<<"|"
            <<filters[i]->getName()<<"|"
            <<filters[i]->getCategory()<<"|"
            <<filters[i]->getIsEnabled()<<"\n";
    }
    file.close();
}

void CatalogFileMgr::toggleFilter(int id)
{
    int count=0;
    Filter** catalog=loadCatalog(count);
    if(catalog==nullptr)
    {
        cout<<"Catalog empty."<<endl;
        return;
    }
    bool found=false;
    for(int i=0;i<count;i++)
    {
        if(catalog[i]->getId()==id)
        {
            catalog[i]->setEnabled(!catalog[i]->getIsEnabled());
            found=true;
        }
    }
    if(!found)
    {
        cout<<"Filter not found."<<endl;
    }
    else
    {
    //saves the updates filters 
        saveCatalog(catalog,count);
        cout<<"Filter toggled successfully."<<endl;
    }
    for(int i=0;i<count;i++) delete catalog[i];
    delete[] catalog;
}
