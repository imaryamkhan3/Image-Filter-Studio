#ifndef pixel_h
#define pixel_h

#include <iostream>
using namespace std;

class Pixel 
{
private:
    int r,g,b;

public:
    Pixel();
    ~Pixel();
    Pixel(int r,int g,int b);
    
    //getters
    int getR() const;
    int getG() const;
    int getB() const;
    //setters
    void setR(int val);
    void setG(int val);
    void setB(int val);

    static int clamp(int v);

    int getBrightness() const;
    char toAsciiChar() const;

    Pixel operator+(const Pixel& x) const;

    friend ostream& operator<<(ostream& out, const Pixel& p);
};

#endif
