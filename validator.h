#ifndef validator_h
#define validator_h
#include <string>
using namespace std;

class Validator 
{
public:
  Validator();
  ~Validator();
    static bool checkCNIC(string s);
    static bool checkPassword(string s);
    static bool checkGender(string c);
    static bool matchPasswords(string a, string b);

    static bool cnicExists(string cnic);
    static bool cnicIsBanned(string cnic);
};

#endif
