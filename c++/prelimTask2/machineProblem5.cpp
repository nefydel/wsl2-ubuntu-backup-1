#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
	int hour;
	int minute;
	int second;

	while (true)
	{
		cout << "Enter Hour (0-23): ";
		cin >> hour;

		if (hour < 0 || hour > 23)
		{
			cout << "<!> Hour should be between 0 and 23. Try again." << endl;
			continue;
		}

		break;
	}

	while (true)
	{
		cout << "Enter Minute (0-59): ";
		cin >> minute;

		if (minute < 0 || minute > 59)
		{
			cout << "<!> Minute should be between 0 and 59. Try again." << endl;
			continue;
		}

		break;
	}

	while (true)
	{
		cout << "Enter Second (0-59): ";
		cin >> second;

		if (second < 0 || second > 59)
		{
			cout << "<!> Second should be between 0 and 59. Try again." << endl;
			continue;
		}

		break;
	}

	int h = hour;
	int m = minute;
	int s = second;

	for (; h >= 0; h--, m = 59)
	{
		for (; m >= 0; m--, s = 59)
		{
			for (; s >= 0; s--)
			{
				cout << setfill('0');
				cout << setw(2) << h << ":"
					 << setw(2) << m << ":"
					 << setw(2) << s << endl;
			}
		}
	}

	// This solution does not need extra variables
	// but tampers with the `hour`, `minute`, and `second` variables
	// for (; hour >= 0; hour--, minute = 59)
	// {
	// 	for (; minute >= 0; minute--, second = 59)
	// 	{
	// 		for (; second >= 0; second--)
	// 		{
	// 			cout << setfill('0');
	// 			cout << setw(2) << hour << ":"
	// 				 << setw(2) << minute << ":"
	// 				 << setw(2) << second << endl;
	// 		}
	// 	}
	// }

	return 0;
}
