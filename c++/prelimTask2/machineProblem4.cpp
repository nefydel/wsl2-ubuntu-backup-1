#include <iostream>
using namespace std;

int main()
{
	int height;

	cout << "Height: ";
	cin >> height;

	for (int i = height; i > 0; i--)
	{
		for (int j = i; j > 0; j--)
		{
			cout << "* ";
		}
		cout << endl;
	}

	// This solution does not need an extra variable
	// but tampers with the `height` variable
	// 	for (; height > 0; height--)
	// {
	// 	for (int j = height; j > 0; j--)
	// 	{
	// 		cout << "* ";
	// 	}
	// 	cout << endl;
	// }

	return 0;
}
