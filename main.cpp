#include<iostream>
#include"admin.h"
#include"customer.h"
using namespace std;

int main()
{
    cout<<endl;
    cout<<endl;
    cout<<"⠂⠄⠄⠂⠁⠁⠂⠄⠄⠂⠁⠁⠂⠄⠄⠂ ⠂⠄⠄⠂⠄⠂⠁⠁⠂⠄⠄⠂ ⠂⠄⠄⠂☆ "<<endl;
    int choice;
    do
    {
        cout<<"\n╔══════════════════════════════════════════╗"<<endl;
        cout<<"║         IMAGE FILTER STUDIO              ║"<<endl;
        cout<<"╠══════════════════════════════════════════╣"<<endl;
        cout<<"║  1. Admin Login                          ║"<<endl;
        cout<<"║  2. Customer Login                       ║"<<endl;
        cout<<"║  3. New Customer? Register here          ║"<<endl;
        cout<<"║  4. Exit                                 ║"<<endl;
        cout<<"╚══════════════════════════════════════════╝"<<endl;
        cout<<"Your choice: ";
        cin>>choice;
       cout<<endl;
       cout<<endl;
        if(choice==1)
        {
            Admin a;
            a.login();
        }
        else if(choice==2)
        {
            Customer c("","","","","","");
            c.login();
        }
        else if(choice==3)
        {
            Customer c("","","","","","");
            c.registerCustomer();
        }
        else if(choice==4)
        {
            cout<<endl<<"Goodbye!"<<"Thanks for using me"<<endl<<endl<<"⊹˚₊‧───────────────‧₊˚⊹"<<endl;
              cout<<endl;
        }
        else
        {
            cout<<"Invalid choice. Try again."<<endl;
        }
    }while(choice!=4);
    
    return 0;
}
