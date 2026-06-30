#include"filter.h"
#include<iostream>
using namespace std;

Filter::Filter(int id,string name,string category)
{
   //cout<<"Filter constructor called: "<<name<<endl;
    this->id=id;
    this->name=name;
    this->category=category;
    isEnabled=true;
}

string Filter::getName() const
{
    return name;
}

int Filter::getId() const
{
    return id;
}

string Filter::getCategory() const
{
    return category;
}

bool Filter::getIsEnabled() const
{
    return isEnabled;
}

void Filter::setEnabled(bool val)
{
    isEnabled=val;
}

Filter::~Filter()
{
    //cout<<"Filter destructor called: "<<name<<endl;
}
