#include <iostream>
#include <string>
using namespace std;

class STUDENT
{
    string name;
    int marks;

public:
    void input()
    {
        cout << "Enter student name: ";
        cin >> name;

        cout << "Enter marks: ";
        cin >> marks;
    }

    friend void display(STUDENT s);
    friend class RESULT;
};

void display(STUDENT s)
{
    cout << "\n[Friend Function: display()]" << endl;
    cout << "Name  : " << s.name << endl;
    cout << "Marks : " << s.marks << endl;
}

class RESULT
{
public:
    void grade(STUDENT s)
    {
        cout << "\n[Friend Class: RESULT]" << endl;
        cout << "Marks accessed by RESULT: " << s.marks << endl;

        cout << "Grade : ";

        if (s.marks >= 90)
            cout << "A+" << endl;
        else if (s.marks >= 75)
            cout << "A" << endl;
        else
            cout << "B" << endl;
    }
};

int main()
{
    STUDENT s[3];
    RESULT r;

    cout << "FRIEND FUNCTION AND FRIEND CLASS" << endl;

    for (int i = 0; i < 3; i++)
    {
        cout << "\nEnter details for Student " << i + 1 << endl;
        s[i].input();
    }

    for (int i = 0; i < 3; i++)
    {
        cout << "\n========== STUDENT " << i + 1
             << " ==========" << endl;

        display(s[i]);
        r.grade(s[i]);
    }

    return 0;
}
