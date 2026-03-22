#include <iostream>
using namespace std;

int main()
{
	for (int row = 1; row <= 10; row++)
	{
		for (int col = 1; col <= 10; col++)
		{
			int product = row * col;

			// The following is just for better formatting
			if (product < 10)
			{
				// if product is 1 digit, print 3 spaces
				cout << "   ";
			}
			else if (product < 100)
			{
				// if product is 2 digits, print 2 spaces
				cout << "  ";
			}
			else if (product < 1000)
			{
				// if product is 3 digits, print 1 space
				cout << " ";
			}

			cout << product;
		} // end for col
		cout << endl;
	} // end for row

	return 0;
}
