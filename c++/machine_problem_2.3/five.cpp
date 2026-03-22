#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    int assign, seatwork, quiz, exam;
    float grade, eGrade;
    string remarks;

    cout << "Assignment Grade: ";
    cin >> assign;

    cout << "Seatwork Grade: ";
    cin >> seatwork;

    cout << "Quiz Grade: ";
    cin >> quiz;

    cout << "Exam Grade: ";
    cin >> exam;

    grade = assign * 0.1 + seatwork * 0.2 + quiz * 0.3 + exam * 0.4;

    if (grade < 75)
    {
        eGrade = 5.00f;
        remarks = "Failed";
    }
    else if (grade < 76)
    {
        eGrade = 3.00f;
        remarks = "Passed";
    }
    else if (grade < 79)
    {
        eGrade = 2.75f;
        remarks = "Fair";
    }
    else if (grade < 82)
    {
        eGrade = 2.50f;
        remarks = "Satisfactory";
    }
    else if (grade < 85)
    {
        eGrade = 2.25f;
        remarks = "Good";
    }
    else if (grade < 88)
    {
        eGrade = 2.00f;
        remarks = "Good";
    }
    else if (grade < 91)
    {
        eGrade = 1.75f;
        remarks = "Very Good";
    }
    else if (grade < 94)
    {
        eGrade = 1.50f;
        remarks = "Very Good";
    }
    else if (grade < 97)
    {
        eGrade = 1.25f;
        remarks = "Excellent";
    }
    else
    {
        eGrade = 1.00f;
        remarks = "Excellent";
    }

    cout << fixed << setprecision(2);
    cout << "General Average: " << grade << endl;
    cout << "Equivalent Grade: " << eGrade << endl;
    cout << "Remarks: " << remarks << endl;

    return 0;
}
