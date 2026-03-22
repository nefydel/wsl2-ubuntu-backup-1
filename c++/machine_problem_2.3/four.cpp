#include <iostream>
using namespace std;

int main()
{
    int grade, prelim, midterm, final;
    float eGrade;

    cout << "Grade: ";
    cin >> grade;

    if (grade < 70)
    {
        eGrade = 5.00f;
    }
    else if (grade < 75)
    {
        eGrade = 4.00f;
    }
    else if (grade < 77)
    {
        eGrade = 3.00f;
    }
    else if (grade < 80)
    {
        eGrade = 2.75f;
    }
    else if (grade < 82)
    {
        eGrade = 2.50f;
    }
    else if (grade < 85)
    {
        eGrade = 2.25f;
    }
    else if (grade < 89)
    {
        eGrade = 2.00f;
    }
    else if (grade < 92)
    {
        eGrade = 1.75f;
    }
    else if (grade < 95)
    {
        eGrade = 1.50f;
    }
    else if (grade < 98)
    {
        eGrade = 1.25f;
    }
    else
    {
        eGrade = 1.00f;
    }

    cout << "Class Card Grade: " << eGrade << endl;

    cout << "Prelim Grade: ";
    cin >> prelim;

    cout << "Midterm Grade: ";
    cin >> midterm;

    cout << "Final Grade: ";
    cin >> final;

    cout << "Total: " << (prelim * 0.3 + midterm * 0.3 + final * 0.4) << endl;

    return 0;
}
