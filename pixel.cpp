#include"pixel.h"
#include<iostream>
using namespace std;

Pixel::Pixel()
{
    r=0;
    g=0;
    b=0;
}
Pixel::~Pixel()
{
}
Pixel::Pixel(int r,int g,int b)
{
    this->r=r;
    this->g=g;
    this->b=b;
}

int Pixel::getR() const
{
    return r;
}

int Pixel::getG() const
{
    return g;
}

int Pixel::getB() const
{
    return b;
}

void Pixel::setR(int val)
{
    r=clamp(val);
}

void Pixel::setG(int val)
{
    g=clamp(val);
}

void Pixel::setB(int val)
{
    b=clamp(val);
}

int Pixel::clamp(int v)
{
    if(v<0) return 0;
    if(v>255) return 255;
    return v;
}

int Pixel::getBrightness() const
{
    return (r+g+b)/3;
}

char Pixel::toAsciiChar() const
{
    int brightness=getBrightness();
    if(brightness<32)  return ' ';
    if(brightness<64)  return '.';
    if(brightness<96)  return ':';
    if(brightness<128) return '-';
    if(brightness<160) return '=';
    if(brightness<192) return '+';
    if(brightness<224) return '*';
    if(brightness<240) return '#';
    return '@';
}
// operator overloading — allows adding two pixels channel by channel
Pixel Pixel::operator+(const Pixel& x) const
{  
   // static function — called without object as Pixel::clamp()
    return Pixel(
        clamp(r+x.r),
        clamp(g+x.g),
        clamp(b+x.b)
    );
}

ostream& operator<<(ostream& out,const Pixel& p)
{
    out<<"("<<p.r<<","<<p.g<<","<<p.b<<")";
    return out;
}
