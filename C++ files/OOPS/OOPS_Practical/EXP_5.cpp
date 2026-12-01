#include <iostream>
using namespace std;

class STUDENT
{
    string name;
    int marks[5];
    int total;
    int maximum;

public:
    void assign()
    {
        cout << "Enter student name: ";
        cin >> name;

        cout << "Enter marks of 5 subjects: ";

        for (int i = 0; i < 5; i++)
        {
            cin >> marks[i];
        }

        maximum = 500;
    }

    void calculateTotal()
    {
        total = 0;

        for (int i = 0; i < 5; i++)
        {
            total += marks[i];
        }
    }

    float calculateAverage()
    {
        return (float)total / 5;
    }

    float calculatePercentage()
    {
        return (float)total / maximum * 100;
    }

    void display()
    {
        cout << "\n========================================\n";
        cout << "           STUDENT REPORT CARD          \n";
        cout << "========================================\n";

        cout << "Student Name    : " << name << endl;
        cout << "----------------------------------------\n";
        cout << "Subject         Marks Obtained\n";
        cout << "----------------------------------------\n";

        for (int i = 0; i < 5; i++)
        {
            cout << "Subject " << i + 1 << "       " << marks[i] << endl;
        }

        cout << "----------------------------------------\n";
        cout << "Total Marks     : " << total << " / " << maximum << endl;
        cout << "Average Marks   : " << calculateAverage() << endl;
        cout << "Percentage      : " << calculatePercentage() << "%\n";
        cout << "========================================\n";
    }
};

int main()
{
    int n;

    cout << "Enter number of students: ";
    cin >> n;

    STUDENT s[n];

    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter details for Student " << i + 1 << endl;
        cout << "----------------------------------------\n";

        s[i].assign();
        s[i].calculateTotal();
    }

    for (int i = 0; i < n; i++)
    {
        s[i].display();
    }

    return 0;
}