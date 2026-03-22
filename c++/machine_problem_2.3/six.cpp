# include <iostream>
using namespace std;

int main()
{
	float gpa;
	string msg = "";
	
	cout << "GPA: ";
	cin >> gpa;
	
	if (gpa >= 0.0f)
		if (gpa < 1.0f) msg = "Failed semester – registration suspended";
	if (gpa >= 1.0f)
		if (gpa < 2.0f) msg = "On probation for next semester";
	if (gpa >= 3.0f)
		if (gpa < 3.5f) msg = "Dean’s list for semester";
		else msg = "Highest honors for semester";
	
	cout << msg << endl;
	return 0;
}
