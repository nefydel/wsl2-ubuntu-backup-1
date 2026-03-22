#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
	cout << fixed << setprecision(1);

	int qualifiers = 0;
	float highestAverage = 0;
	float lowestAverage = 100;

	for (int currentStudent = 1; currentStudent <= 10; currentStudent++)
	{
		float currentStudentGradeSum = 0;

		cout << "Student #" << currentStudent << " grades:" << endl;

		for (int currentSubject = 1; currentSubject <= 8;)
		{
			float currentSubjectGrade;

			cout << "|  Subject #" << currentSubject << " grade: ";
			cin >> currentSubjectGrade;

			if (currentSubjectGrade < 0 || currentSubjectGrade > 100)
			{
				cout << "<!>  Subject grade must be between 0 and 100." << endl;
				continue;
			}

			currentStudentGradeSum += currentSubjectGrade;
			currentSubject++;
		} // end for currentSubject

		float currentStudentAverageGrade = currentStudentGradeSum / 8;
		cout << ">> Average grade: " << currentStudentAverageGrade << endl;

		if (currentStudentAverageGrade >= 90)
		{
			cout << "[*] Student #" << currentStudent
				 << " qualifies for the Dean's List." << endl;
			qualifiers++;
		}

		if (currentStudentAverageGrade > highestAverage)
			highestAverage = currentStudentAverageGrade;

		if (currentStudentAverageGrade < lowestAverage)
			lowestAverage = currentStudentAverageGrade;

		cout << endl;
	} // end for currentStudent

	cout << "No. of Qualifiers: " << qualifiers << endl;
	cout << "Lowest Average: " << lowestAverage << endl;
	cout << "Highest Average: " << highestAverage << endl;

	return 0;
}
