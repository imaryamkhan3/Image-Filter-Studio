#ifndef imagefilemgr_h
#define imagefilemgr_h

#include "image.h"

#include <string>
using namespace std;

class ImageFileMgr 
{
public:
    ImageFileMgr();
   ~ImageFileMgr();
    Image* loadImage(string path);

    void saveAsPNG(Image* img, string path);
    void saveAsJPG(Image* img, string path);

    static bool isJPG(string path);
    static bool isPNG(string path);
};

#endif
