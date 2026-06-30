#ifndef filtersession_h
#define filtersession_h
#include "image.h"
#include "filter.h"
#include <string>
using namespace std;

class FilterSession 
{
private:
    Image* image;
    Filter** pipeline; //array of pointers to filter 
    int filterCount;
    int capacity;
    string customerCNIC;
    string timestamp;

    void resize(); 

public:
    FilterSession(string cnic);
    ~FilterSession();
   void setImage(Image* img); 
    void loadImage(string path);

    FilterSession& addFilter(Filter* f); //method chaining

    void applyPipeline();
    void saveResult();

    static string generateTimestamp();

    string getPipelineString() const;
};

#endif
