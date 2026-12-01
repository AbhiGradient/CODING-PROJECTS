#include <iostream>
#include <string>
using namespace std;

class PERSON
{
protected:
    string name;

public:
    PERSON()
    {
        cout << "PERSON constructor called" << endl;
    }

    void inputName()
    {
        cout << "Enter name: ";
        cin >> name;
    }

    virtual void display()
    {
        cout << "Name   : " << name << endl;
    }

    virtual ~PERSON()
    {
        cout << "PERSON destructor called" << endl;
    }
};

// Single inheritance
class STUDENT : virtual public PERSON
{
protected:
    int roll;

public:
    STUDENT() : roll(0)
    {
        cout << "STUDENT constructor called" << endl;
    }

    void inputRoll()
    {
        cout << "Enter roll number: ";
        cin >> roll;
    }

    void display() override
    {
        cout << "Name   : " << name << endl;
        cout << "Roll   : " << roll << endl;
    }

    ~STUDENT()
    {
        cout << "STUDENT destructor called" << endl;
    }
};

// Multilevel inheritance
class RESULT : public STUDENT
{
    int marks;

public:
    RESULT() : marks(0)
    {
        cout << "RESULT constructor called" << endl;
    }

    void inputMarks()
    {
        cout << "Enter marks: ";
        cin >> marks;
    }

    void display() override
    {
        STUDENT::display();
        cout << "Marks  : " << marks << endl;
    }

    ~RESULT()
    {
        cout << "RESULT destructor called" << endl;
    }
};

// Hierarchical and multiple inheritance
class TEACHER : virtual public PERSON
{
protected:
    string subject;

public:
    TEACHER()
    {
        cout << "TEACHER constructor called" << endl;
    }

    void inputSubject()
    {
        cout << "Enter subject: ";
        cin >> subject;
    }

    void display() override
    {
        cout << "Name    : " << name << endl;
        cout << "Subject : " << subject << endl;
    }

    ~TEACHER()
    {
        cout << "TEACHER destructor called" << endl;
    }
};

// Hybrid inheritance
// STUDENT and TEACHER share one virtual PERSON base
class TEACHING_ASSISTANT : public STUDENT, public TEACHER
{
public:
    TEACHING_ASSISTANT()
    {
        cout << "TEACHING_ASSISTANT constructor called" << endl;
    }

    void display() override
    {
        cout << "Name    : " << name << endl;
        cout << "Roll    : " << roll << endl;
        cout << "Subject : " << subject << endl;
    }

    ~TEACHING_ASSISTANT()
    {
        cout << "TEACHING_ASSISTANT destructor called" << endl;
    }
};

// Demonstrating ambiguity in multiple inheritance
class A
{
public:
    void show()
    {
        cout << "Show function of class A" << endl;
    }
};

class B
{
public:
    void show()
    {
        cout << "Show function of class B" << endl;
    }
};

class C : public A, public B
{
};

int main()
{
    cout << "\n1. SINGLE INHERITANCE" << endl;

    STUDENT s;
    s.inputName();
    s.inputRoll();
    s.display();

    cout << "\n2. MULTILEVEL INHERITANCE" << endl;

    RESULT r;
    r.inputName();
    r.inputRoll();
    r.inputMarks();
    r.display();

    cout << "\n3. HIERARCHICAL INHERITANCE" << endl;

    TEACHER t;
    t.inputName();
    t.inputSubject();
    t.display();

    cout << "\n4. MULTIPLE AND HYBRID INHERITANCE" << endl;

    TEACHING_ASSISTANT ta;
    ta.inputName();
    ta.inputRoll();
    ta.inputSubject();
    ta.display();

    cout << "\n5. AMBIGUITY RESOLUTION" << endl;

    C obj;

    // obj.show(); // Error: ambiguous call

    obj.A::show();
    obj.B::show();

    cout << "\nEND OF PROGRAM" << endl;

    return 0;
}