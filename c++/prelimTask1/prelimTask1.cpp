#include <iostream>
using namespace std;

int main()
{
	int passed = 0;
	int failed = 0;

	int resultsRecorded = 0;
	int result;

	while (resultsRecorded < 10)
	{
		cout << "(" << resultsRecorded + 1 << ") " << "Enter result (1=pass, 2=fail): ";
		cin >> result;

		switch (result)
		{
		case 1:
			passed++;
			resultsRecorded++;
			break;
		case 2:
			failed++;
			resultsRecorded++;
			break;
		default:
			cout << result << " is invalid. Result should only be 1 or 2. Try again." << endl;
			continue;
			break;
		}
	}

	cout << "Passed " << passed << endl;
	cout << "Failed " << failed << endl;

	if (passed > 8) cout << "Raise tuition" << endl;

	return 0;
}
