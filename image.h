#ifndef image_h
#define image_h

#include "pixel.h"
#include "saveable.h"
#include "display.h"
#include <string>
using namespace std;

class FilterSession;
// multiple inheritance — Image implements both Saveable and Display interfaces
class Image : public Saveable, public Display 
{
private:
    Pixel** grid;
    int width;
    int height;

public:
    Image(int w,int h);
    Image(const Image& i);
    ~Image();

    Pixel& at(int row,int col);

    int getWidth() const;
    int getHeight() const;

    void displayASCII() const;
    void generatePattern();
    bool loadFromFile(string path);
   
   //implementing interfaces
    void save(string path) override;
    void show() override;
  // friend class — FilterSession can access private members of Image directly
    friend class FilterSession;
};

#endif
