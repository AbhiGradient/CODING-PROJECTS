#include <iostream>
using namespace std;


class cricketer{
public:
    string name;
    int run;

    cricketer(string name, int run){
        this -> name = name;
        this->run = run;
    }

    void display(){
        cout << "------------------------------------------------------\n";
        cout << "cricketer details: \n";
        cout << "Name: " << name << "\t"
             << "Run: " << run << endl;
        cout << "------------------------------------------------------\n";
    }

};
int main(){
    cricketer c1("virat kohli", 10000);
   cricketer c2("sachin tendulkar", 12000);
   c1.display();
   c2.display();


    return 0;
}